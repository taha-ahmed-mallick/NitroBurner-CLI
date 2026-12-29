#include <iostream>
#include <iomanip>
#include <fstream>
#include <libserialport.h>
using namespace std;

// accepts an argument of port and a file location
// usage
// exe port file-path
int main(int argc, char *argv[])
{
    byte rom_img[32768];
    sp_port *port = nullptr;
    if (sp_get_port_by_name(argv[1], &port) != SP_OK)
    {
        cout << "ERR: PORT NOT FOUND" << endl;
        return 1;
    }
    if (sp_open(port, SP_MODE_READ_WRITE) != SP_OK)
    {
        cout << "ERR: FAILED TO OPEN PORT" << endl;
        return 1;
    }

    ofstream binOut(argv[2], ios::binary);

    sp_set_baudrate(port, 115200);
    sp_set_parity(port, SP_PARITY_NONE);
    sp_set_bits(port, 8);
    sp_set_stopbits(port, 1);
    sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE);

    sp_flush(port, SP_BUF_BOTH);

    cout << "Serial port opened" << endl;
    char buff[43] = {0};
    sp_blocking_read(port, buff, sizeof(buff) - 1, 2000);
    cout << buff << endl;
    char cmd = 'R';
    sp_blocking_write(port, &cmd, 1, 500);
    sp_blocking_read(port, rom_img, sizeof(rom_img), 5000);
    cout << "The first 16 bytes:" << endl;
    for (int i = 0; i < 16; i++)
        cout << hex << setfill('0') << setw(2) << (int)rom_img[i] << " ";
    cout << endl;

    binOut.write((char *)&rom_img, 32768);
    binOut.close();
    cout << "Written to the file: " << argv[2] << endl;
    sp_close(port);
    sp_free_port(port);
    return 0;
}
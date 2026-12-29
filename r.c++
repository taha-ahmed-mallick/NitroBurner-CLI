#include <iostream>
#include <libserialport.h>
using namespace std;

string read_until(sp_port *port, const string &end_marker, size_t timeout)
{
    string buffer;
    char chunk[512];
    while (true)
    {
        sp_return n = sp_blocking_read_next(port, chunk, sizeof(chunk), timeout);
        if (n < 0)
        {
            cerr << "Some Serial read error" << endl;
            break;
        }
        if (n == 0)
        {
            cerr << "Timed out" << endl;
            break;
        }
        buffer.append(chunk, n);
        if (buffer.find(end_marker) != string::npos)
            break;
    }
    return buffer;
}

// accepts an argument of port
int main(int argc, char *argv[])
{
    sp_port *port = nullptr;
    if (sp_get_port_by_name(argv[1], &port) != SP_OK)
    {
        cout << "smth def going wrong here" << endl;
        return 1;
    }
    cout << "Opening serial port" << endl;
    if (sp_open(port, SP_MODE_READ_WRITE) != SP_OK)
    {
        cout << "Can't open serial port" << endl;
        sp_free_port(port);
        return 1;
    }
    sp_set_baudrate(port, 115200);
    sp_set_bits(port, 8);
    sp_set_parity(port, SP_PARITY_NONE);
    sp_set_stopbits(port, 1);
    sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE);

    cout << "Waiting for arduino to wake up...\n";
    char buff[256] = {};
    sp_blocking_read(port, buff, sizeof(buff) - 1, 3000);
    cout << "READ: " << buff << endl;
    for (int i = 0; buff[i] != 0; i++)
        buff[i] = 0;
    sp_blocking_read(port, buff, sizeof(buff) - 1, 1000);
    cout << "READ: " << buff << endl; // this shouldn't print anything as there isn't anything left in the buffer
    char cmd = 'v';
    sp_blocking_write(port, &cmd, 1, 1000);
    int recieved = sp_blocking_read(port, buff, sizeof(buff) - 1, 1000);
    if (recieved > 0)
        cout << buff << endl;
    cmd = 'r';
    sp_blocking_write(port, &cmd, 1, 1000);
    string end_marker = "======================Read Complete======================";
    string rx = read_until(port, end_marker, 1500);
    cout << rx << endl;
    sp_close(port);
    sp_free_port(port);
    return 0;
}
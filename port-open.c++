#include <iostream>
#include <chrono>
#include <thread>
#include <libserialport.h>

int main()
{
    sp_port *port = nullptr;

    // Obtain a reference to the serial port
    if (sp_get_port_by_name("/dev/ttyUSB0", &port) != SP_OK)
    {
        std::cerr << "Could not find serial port\n";
        return 1;
    }

    // Open the port
    if (sp_open(port, SP_MODE_READ_WRITE) != SP_OK)
    {
        std::cerr << "Could not open serial port\n";
        sp_free_port(port);
        return 1;
    }

    // Configure the serial connection
    sp_set_baudrate(port, 115200);
    sp_set_bits(port, 8);
    sp_set_parity(port, SP_PARITY_NONE);
    sp_set_stopbits(port, 1);
    sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE);

    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    std::cout
        << "Serial port opened\n";
    sp_flush(port, SP_BUF_INPUT);

    char cmd = 'v';
    int result = sp_blocking_write(port, &cmd, 1, 1000);
    std::cout << result << std::endl;
    char buffer[256] = {};
    int recieved = sp_blocking_read(port, buffer, sizeof(buffer) - 1, 2000);
    if (recieved > 0)
        std::cout.write(buffer, recieved);

    // Release resources
    sp_close(port);
    sp_free_port(port);

    return 0;
}
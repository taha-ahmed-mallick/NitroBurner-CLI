#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <libserialport.h>

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: nitro-test <port>\n";
        return 1;
    }

    sp_port* port = nullptr;

    if (sp_get_port_by_name(argv[1], &port) != SP_OK)
    {
        std::cerr << "Invalid serial port\n";
        return 1;
    }

    if (sp_open(port, SP_MODE_READ_WRITE) != SP_OK)
    {
        std::cerr << "Could not open serial port\n";
        sp_free_port(port);
        return 1;
    }

    if (sp_set_baudrate(port, 115200) != SP_OK ||
        sp_set_bits(port, 8) != SP_OK ||
        sp_set_parity(port, SP_PARITY_NONE) != SP_OK ||
        sp_set_stopbits(port, 1) != SP_OK ||
        sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE) != SP_OK)
    {
        std::cerr << "Serial configuration failed\n";
        sp_close(port);
        sp_free_port(port);
        return 1;
    }

    // Allow the Uno to finish resetting
    std::this_thread::sleep_for(
        std::chrono::milliseconds(2000)
    );

    // Discard startup messages
    sp_flush(port, SP_BUF_INPUT);

    char command = 'v';

    int written = sp_blocking_write(
        port, &command, 1, 1000
    );

    if (written != 1)
    {
        std::cerr << "Failed to send command\n";
        sp_close(port);
        sp_free_port(port);
        return 1;
    }

    std::string response;

    // Read the response until newline or timeout
    while (response.size() < 128)
    {
        char c;
        int received = sp_blocking_read_next(
            port, &c, 1, 2000
        );

        if (received <= 0)
            break;

        response += c;

        if (c == '\n')
            break;
    }

    if (response.empty())
    {
        std::cerr << "No response from Arduino\n";
    }
    else
    {
        std::cout << response;
    }

    sp_close(port);
    sp_free_port(port);

    return response.empty() ? 1 : 0;
}
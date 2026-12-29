#include <iostream>
#include <iomanip>
#include <libserialport.h>
using namespace std;

int main(int argc, char *argv[])
{
    sp_port **ports = nullptr;
    if (sp_list_ports(&ports) != SP_OK)
    {
        cerr << "\e[1;31mFailed to enumerate ports.\e[0m" << endl;
        return 1;
    }

    if (ports[0] != nullptr)
        cout << "\e[1;32mSerial Ports found:\e[0m" << endl;

    int i;
    for (i = 0; ports[i] != nullptr; i++)
    {
        sp_port *port = ports[i];
        const char *name = sp_get_port_name(port);
        const char *desc = sp_get_port_description(port);
        cout << (name ? name : "<unknown>");
        if (desc && desc[0] != '\0')
            cout << " - " << desc;
        if (sp_get_port_transport(port) == SP_TRANSPORT_USB)
        {
            int vid = -1, pid = -1;
            if (sp_get_port_usb_vid_pid(port, &vid, &pid) == SP_OK)
                cout << " [" << hex << setfill('0') << setw(4) << vid << ":" << setw(4) << pid << dec << setfill(' ') << "]";
            const char *mfg = sp_get_port_usb_manufacturer(port);
            const char *prod = sp_get_port_usb_product(port);
            bool has_mfg = mfg && mfg[0] != '\0';
            bool has_prod = prod && prod[0] != '\0';
            if (has_mfg || has_prod)
                cout << " (" << (has_mfg ? mfg : "") << (has_mfg && has_prod ? ", " : "") << (has_prod ? prod : "") << ")";
        }
        cout << endl;
    }

    sp_free_port_list(ports);

    if (i == 0)
    {
        cerr << "\e[1;33mNo Serial ports available.\e[0m" << endl;
        return 1;
    }
    return 0;
}
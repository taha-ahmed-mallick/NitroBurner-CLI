#include <iostream>
#include <libserialport.h>
using namespace std;

int main(int argc, char* argv[]) {
    sp_port* port = nullptr;
    if (sp_get_port_by_name(argv[1], &port) != SP_OK) {
        cout << "smth def going wrong here" << endl;
        return 1;
    }
    return 0;
}
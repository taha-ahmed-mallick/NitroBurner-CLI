#include <iostream>

int main() {
    #if defined(__x86_64__) || defined(_M_X64) || defined(__aarch64__)
        std::cout << "64-bit architecture\n";
    #elif defined(__i386__) || defined(_M_IX86) || defined(__arm__)
        std::cout << "32-bit architecture\n";
    #else
        std::cout << "Other architecture\n";
    #endif
    return 0;
}

#include <iostream>

#include "interface.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "use it properly you dummy ^-^";
        return 1;
    }
    const std::string iface_name = argv[1];
    InterfaceInfo info{};
    if (!get_interface_info(iface_name,info)) {
        std::cerr << "cant read ipv4 and mac";
        return 1;
    }
    std::cout << "Interface: " << info.name << "\n";
    std::cout << "IP:        " << ip_to_string(info.ip) << "\n";
    std::cout << "Netmask:   " << ip_to_string(info.netmask) << "\n";
    std::cout << "MAC:       " << mac_to_string(info.mac) << "\n";
    return 0;
}

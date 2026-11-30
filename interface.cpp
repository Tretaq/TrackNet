#include "interface.hpp"
#include <arpa/inet.h>
#include <ifaddrs.h>

bool get_interface_info(const std::string& name, InterfaceInfo& out) {
    ifaddrs* list = nullptr;
    if (getifaddrs(&list) == -1) {
    }
}
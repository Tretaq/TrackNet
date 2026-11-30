#include "interface.hpp"
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netpacket/packet.h>
#include <cstdio>
#include <cstring>

bool get_interface_info(const std::string& name, InterfaceInfo& out) {
    ifaddrs* list = nullptr;
    if (getifaddrs(&list) == -1) {
            perror("getifaddrs");
        return false;
    }
    bool have_ip = false;
    bool have_mac = false;

    for (ifaddrs* cur = list; cur != nullptr; cur = cur->ifa_next) {
        if (cur->ifa_addr == nullptr) {
            continue;
        }
        if (name != cur->ifa_name) {
            continue;
        }
        if (cur->ifa_addr->sa_family == AF_INET) {
            auto* addr = reinterpret_cast<sockaddr_in*>(cur->ifa_addr);// converts generic sockaddr pointers to IPv4 specific pointers
            auto* mask = reinterpret_cast<sockaddr_in*>(cur->ifa_netmask);
            out.ip = addr->sin_addr.s_addr;
            out.netmask = mask->sin_addr.s_addr;
            out.name = name;
            have_ip = true;
        }
        else if (cur->ifa_addr->sa_family == AF_PACKET) {
            auto* sll = reinterpret_cast<sockaddr_ll*>(cur->ifa_addr);
            if (sll->sll_halen >= 6) {
                std::memcpy(out.mac.data(), sll->sll_addr, 6);// copies 6 bytes
                out.index = sll->sll_ifindex;// saves numeric interface
                have_mac = true;
            }
        }
    }
    freeifaddrs(list);
    return have_ip && have_mac;
}

std::string ip_to_string(uint32_t ip_net_order) {
    in_addr addr{};
}
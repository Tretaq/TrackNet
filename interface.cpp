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
            if ( cur->ifa_netmask == nullptr) {
                continue;
            }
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
    addr.s_addr = ip_net_order; // wraps into a struct inet_ntop expects | copies into a struct expected by POSIX networking funcs
    char buf[INET_ADDRSTRLEN]{};//create a 16 byte array of characters and fill with null terminators
    if (inet_ntop(AF_INET, &addr, buf, sizeof(buf)) == nullptr) { // convert bin to asci
        return  {};
    }
    return std::string(buf);
}

std::string mac_to_string(const std::array<uint8_t,6>& mac) {
    char buf[18]{};
    std::snprintf(buf,sizeof(buf),"%02x:%02x:%02x:%02x:%02x:%02x",mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
    return std::string(buf);
}

#include "subnet.hpp"
#include <arpa/inet.h>

Subnet calculate_subnet(uint32_t ip_net_order, uint32_t netmask_net_order) {
    const uint32_t ip = ntohl(ip_net_order);
    const uint32_t mask = ntohl(netmask_net_order);
    Subnet result{};
    result.network_host = ip & mask;
    result.broadcast_host = ip | ~mask;
    return result;
}

std::vector<uint32_t> list_hosts(const Subnet &subnet, uint32_t own_ip_net_order) {
    std::vector<uint32_t> hosts;
    if (subnet.broadcast_host - subnet.network_host < 2) {
        return hosts;
    }
    for (uint32_t addr = subnet.network_host + 1; addr < subnet.broadcast_host; ++ addr) {
        const uint32_t addr_net_order = htonl(addr);
        if (addr_net_order == own_ip_net_order) {
            continue;
        }
        hosts.push_back(addr_net_order);
    }
    return hosts;
}

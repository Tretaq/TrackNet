#pragma once
#include <cstdint>
#include <vector>
struct Subnet {
    uint32_t network_host = 0;
    uint32_t broadcast_host = 0;
};


Subnet calculate_subnet(uint32_t ip_net_order, uint32_t netmask_net_order);

std::vector<uint32_t> list_hosts(const Subnet& subnet, uint32_t own_ip_net_order);
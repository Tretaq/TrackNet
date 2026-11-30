#pragma once
#include <array>
#include <cstdint>
#include <string>

struct InterfaceInfo {
    std::string name;
    uint32_t ip = 0;
    uint32_t netmask = 0;
    std::array<uint8_t,6> mac{};
    int index = 0;
};
bool get_interface_info(const std::string& name, InterfaceInfo& out);

std::string ip_to_string(uint32_t ip_net_order);
std::string mac_to_string(const std::array<uint8_t, 6>& mac);
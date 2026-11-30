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

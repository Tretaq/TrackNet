#pragma once
#include <pcap/pcap.h>
#include <array>
#include <chrono>

#include "interface.hpp"

struct Device {
    uint32_t ip = 0;
    std::array<uint8_t,6> mac{};
};
pcap_t* open_capture(const InterfaceInfo& iface);

bool parse_arp_reply(const u_char* data, bpf_u_int32 caplen, Device& out);
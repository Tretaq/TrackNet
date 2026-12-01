#pragma once
#include <array>
#include <cstdint>

struct __attribute__((packed)) EthernetHeader {
    uint8_t dst[6];
    uint8_t src[6];
    uint16_t ethertype;
};

struct __attribute__((packed)) ArpPacket {

};
struct arp {

};
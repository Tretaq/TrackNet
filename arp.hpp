#pragma once
#include <array>
#include <cstdint>
#include <pcap/bpf.h>

#include "interface.hpp"


struct __attribute__((packed)) EthernetHeader {
    uint8_t dst[6];
    uint8_t src[6];
    uint16_t ethertype;
};

struct __attribute__((packed)) ArpPacket {
    uint16_t htype;
    uint16_t ptype;
    uint8_t hlen;
    uint8_t plen;
    uint16_t oper;
    uint8_t sender_mac[6];
    uint32_t sender_ip;
    uint8_t target_mac[6];
    uint32_t target_ip;
};
struct __attribute__((packed)) ArpFrame {
    EthernetHeader eth;
    ArpPacket arp;
};
static_assert(sizeof(ArpFrame) == 42, "Arp frame must be 42 bytes");

ArpFrame build_arp_request(const InterfaceInfo& iface, uint32_t target_ip_net_order);

int open_arp_socket();
bool send_arp_request(int fd, const InterfaceInfo& iface, uint32_t target_ip_net_order);


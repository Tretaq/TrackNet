#include "arp.hpp"
#include <algorithm>
#include <cstdio>
#include <arpa/inet.h>
#include <net/ethernet.h>
#include <netpacket/packet.h>
#include <sys/socket.h>
#include <cstring>
#include <netinet/in.h>

ArpFrame build_arp_request(const InterfaceInfo &iface, uint32_t target_ip_net_order) {
    ArpFrame frame{};
    std::memset(frame.eth.dst, 0xff, sizeof(frame.eth.dst));
    std::memcpy(frame.eth.src, iface.mac.data(), sizeof(frame.eth.src));
    frame.eth.ethertype = htons(ETH_P_ARP);

    frame.arp.htype = htons(1);
    frame.arp.ptype = htons(ETH_P_IP);

    frame.arp.hlen = 6;
    frame.arp.plen = 4;

    frame.arp.oper = htons(1);
    std::memcpy(frame.arp.sender_mac,iface.mac.data(), sizeof(frame.arp.sender_mac));
    frame.arp.sender_ip = iface.ip;
    frame.arp.target_ip = target_ip_net_order;

    return frame;
}

int open_arp_socket() {
    int fd = ::socket(AF_PACKET,SOCK_RAW, htons(ETH_P_ARP));
    if (fd<0) {
        std::perror("socket");
        return -1;
    }
    return fd;
}

bool send_arp_request(int fd, const InterfaceInfo& iface, uint32_t target_ip_net_order){
    const ArpFrame frame = build_arp_request(iface, target_ip_net_order);
    sockaddr_ll dest{};
    dest.sll_family = AF_PACKET;
    dest.sll_ifindex = iface.index;
    dest.sll_halen = 6;
    std::fill_n(dest.sll_addr, 6, 0xff);
    const ssize_t sent = sendto(fd,&frame,sizeof(frame),0,reinterpret_cast<const  sockaddr*>(&dest),sizeof(dest));
    if (sent < 0){return false;}
    return static_cast<size_t>(sent) == sizeof(frame);
};

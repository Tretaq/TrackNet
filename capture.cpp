#include "capture.hpp"

#include <algorithm>
#include <cstring>
#include <linux/if_ether.h>

#include "arp.hpp"

pcap_t *open_capture(const InterfaceInfo &iface) {
    char errbuf[PCAP_ERRBUF_SIZE]{};
    pcap_t*  handle = pcap_open_live(iface.name.c_str(), 128,0,100,errbuf);
    if (handle == nullptr) {
        std::fprintf(stderr, "pcap_open_live: %s\n",errbuf);
        return nullptr;
    }
    bpf_program prog{};
    const char* expr = "arp and arp[6:2] == 2";
    if (pcap_compile(handle,&prog,expr,1,PCAP_NETMASK_UNKNOWN) == -1) {
        std::fprintf(stderr, "pcap_compile: %s\n", pcap_geterr(handle));
        pcap_close(handle);
        return nullptr;
    }
    if (pcap_setfilter(handle, &prog) == -1){
        std::fprintf(stderr, "pcap_setfilter: %s\n",pcap_geterr(handle));
        pcap_freecode(&prog);
        pcap_close(handle);
        return nullptr;
    }
    pcap_freecode(&prog);
    return handle;
}

bool parse_arp_reply(const u_char* data, bpf_u_int32 caplen, Device& out){
    if (data == nullptr || caplen < sizeof(ArpFrame)){
        return false;
    }
    const auto* frame = reinterpret_cast<const ArpFrame*>(data);
    if (ntohs(frame->eth.ethertype) != ETH_P_ARP){
        return false;
    }
    if (ntohs(frame->arp.htype) != 1 || ntohs(frame->arp.ptype) != ETH_P_IP) {
        return false;
    }
    if (frame->arp.hlen != 6 || frame->arp.plen != 4) {
        return false;
    }
    if (ntohs(frame->arp.oper)!= 2) {
        return false;
    }
    out.ip = frame->arp.sender_ip;
    std::memcpy(out.mac.data(), frame->arp.sender_mac, sizeof(out.mac));
    return true;
}

std::vector<Device> collect_replies(pcap_t *handle, std::chrono::milliseconds window) {
    std::vector<Device> found;
    const auto deadline = std::chrono::steady_clock::now() + window;
    while (std::chrono::steady_clock::now() < deadline) {
        pcap_pkthdr* header = nullptr;
        const u_char* data = nullptr;
        const int rc = pcap_next_ex(handle,&header,&data);
        if (rc == 1) {
            if (header == nullptr || data == nullptr) {
                continue;
            }
            Device dev{};
            if (parse_arp_reply(data,header->caplen,dev)) {
                const bool already_present = std::any_of(
                    found.begin(),
                    found.end(),
                    [&dev](const Device& existing){
                        return existing.ip == dev.ip && std::equal(std::begin(existing.mac), std::end(existing.mac),
                            std::begin(dev.mac));
                });
                if (!already_present) {
                    found.push_back(dev);
                }
            }
        } else if (rc == 0) {
            continue;
        } else if (rc == -1) {
            break;
        } else if (rc == -2) {
            break;
        }
    }
    return found;
}

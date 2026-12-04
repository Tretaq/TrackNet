#include "capture.hpp"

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
    if (ntohs(frame->eth.ethertype) != ETH_P_ARP)
    {
        return false;
    }
}

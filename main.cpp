#include <iostream>
#include <unistd.h>
#include <chrono>
#include <thread>
#include <netinet/in.h>

#include "arp.hpp"
#include "capture.hpp"
#include "interface.hpp"
#include "subnet.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "use it properly you dummy ^-^";
        return 1;
    }
    const std::string iface_name = argv[1];
    InterfaceInfo info{};
    if (!get_interface_info(iface_name,info)) {
        std::cerr << "cant read ipv4 and mac";
        return 1;
    }
    const Subnet subnet = calculate_subnet(info.ip, info.netmask);
    const uint64_t range_size = static_cast<uint64_t>(subnet.broadcast_host) - subnet.network_host + 1;
    if (range_size > 65536) {
        std::cerr << "subnet exceeds /16 " << range_size << "\n";
        return 1;
    }
    const std::vector<uint32_t> hosts = list_hosts(subnet,info.ip);
    std::cout << "Network:   " << ip_to_string(htonl(subnet.network_host)) << "\n";
    std::cout << "Broadcast: " << ip_to_string(htonl(subnet.broadcast_host)) << "\n";
    std::cout << "Usable hosts: " << hosts.size() << "\n";
    if (!hosts.empty()) {
        std::cout << "First      " <<  ip_to_string(hosts.front()) << "\n";
        std::cout << "Last       " << ip_to_string(hosts.back()) << "\n";
    }
    std::cout << "Interface: " << info.name << "\n";
    std::cout << "IP:        " << ip_to_string(info.ip) << "\n";
    std::cout << "Netmask:   " << ip_to_string(info.netmask) << "\n";
    std::cout << "MAC:       " << mac_to_string(info.mac) << "\n";

    pcap_t* cap = open_capture(info);
    if (cap == nullptr) {
        return 1;
    }
    const int fd = open_arp_socket();
    if (fd < 0) {
        pcap_close(cap);
        return 1;
    }
    size_t sent_ok = 0;
    size_t sent_failed = 0;
    for (uint32_t target_ip : hosts) {
        if (send_arp_request(fd,info,target_ip)) {
            ++sent_ok;
        } else {
            ++sent_failed;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    std::cout << "sent " << sent_ok << " requests, " << sent_failed << " failed\n";
    const auto devices = collect_replies(cap,std::chrono::milliseconds(2000));
    for (const auto& dev : devices) {
        std::cout << ip_to_string(dev.ip) << " " << mac_to_string(dev.mac) << "\n";
    }
    std::cout << "found " << devices.size() << "devices\n";
    pcap_close(cap);
    close(fd);


    return 0;
}

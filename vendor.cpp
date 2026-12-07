#include "vendor.hpp"
#include <fstream>
#include <cctype>

uint32_t oui_key(const std::array<uint8_t, 6> &mac) {
    return (static_cast<uint32_t>(mac[0] << 16) | (static_cast<uint32_t>(mac[1]) << 8) | static_cast<uint32_t>(mac[2]));
}

bool is_locally_administered(const std::array<uint8_t, 6>& mac){
    return (mac[0] & 0x02U) != 0;
}

bool parse_oui_line(const std::string& line, uint32_t& key_out, std::string& vendor_out){
    constexpr std::string_view marker = "(hex)";
    const size_t pos = line.find(marker.data() , 0 , marker.size());
    if (pos == std::string::npos) {
        return false;
    }
    if (line.size() < 8) {
        return false;
    }
    if (line[2] != '-' || line[5] != '-') {
        return false;
    }
    const std::string b0_str = line.substr(0,2);
    const std::string b1_str = line.substr(3,2);
    const std::string b2_str = line.substr(6,2);

    auto is_hex_pair = [](const std::string&s) {
        return s.size() == 2 && std::isxdigit(static_cast<unsigned char>(s[0])) && std::isxdigit(static_cast<unsigned char>(s[1]));
    };

}

bool VendorDb::load(const std::string &path) {
    std::ifstream in(path);
    if (!in) {
        return false;
    }
    std::string line;
    while (std::getline(in,line)) {
        uint32_t key = 0;
    }


}

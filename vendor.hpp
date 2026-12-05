#pragma once
#include <array>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <unordered_map>
class VendorDb {
public:
    bool load(const std::string& path);
    std::string lookup(const std::array<__uint8_t,6>& mac) const;
    size_t size() const { return table_.size();}
private:
    std::unordered_map<__uint32_t,std::string> table_;
};

bool is_locally_administered(const std::array<uint8_t,6>& mac);
uint32_t oui_key(const std::array<uint8_t,6>& mac);
bool parse_oui_line(const std::string& line, uint32_t& key_out, std::string& vendor_out);
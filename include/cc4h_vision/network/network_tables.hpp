#ifndef TABLES_HPP
#define TABLES_HPP

#include <memory>
#include <string>
#include <unordered_map>

#include "cc4h_vision/network/nt_entry.hpp"
#include "networktables/NetworkTable.h"

namespace cc4h_vision {

class NetworkTables {
    std::unordered_map<std::string, NTEntry> entries;
    std::shared_ptr<nt::NetworkTable> table;

public:
    NetworkTables(unsigned int team_number, std::string table_name,
                  bool server_host, std::string uniqueness = "") noexcept;
    [[nodiscard]]
    NTEntry& operator[](std::string key) noexcept;
};

}  // namespace cc4h_vision

#endif  // TABLES_HPP

#ifndef TABLES_HPP
#define TABLES_HPP

#include <memory>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "cc4h_vision/network/nt_entry.hpp"
#include "networktables/NetworkTable.h"

namespace cc4h_vision {

class NetworkTable {
    std::unordered_map<std::string, NTEntry> entries;
    std::unordered_map<std::string, std::unique_ptr<NetworkTable>> subtables;
    std::shared_ptr<nt::NetworkTable> table;

public:
    /**
     * @brief Constructs a new root-level NetworkTable.
     */
    NetworkTable(int team_number, std::string_view table_name,
                 bool is_server_host) noexcept;

    /**
     * @brief Constructs a NetworkTable from an existing table.
     */
    NetworkTable(std::shared_ptr<nt::NetworkTable> table) noexcept;

    NetworkTable& get_subtable(std::string table_name) noexcept;

    [[nodiscard]]
    NTEntry& operator[](std::string key) noexcept;
};

}  // namespace cc4h_vision

#endif  // TABLES_HPP

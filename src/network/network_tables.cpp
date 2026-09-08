#include "cc4h_vision/network/network_tables.hpp"

#include <networktables/NetworkTable.h>

#include <expected>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include "cc4h_vision/network/nt_entry.hpp"
#include "networktables/NetworkTableInstance.h"

cc4h_vision::NetworkTable::NetworkTable(
    std::shared_ptr<nt::NetworkTable> table) noexcept
    : table(std::move(table)) {}

cc4h_vision::NetworkTable::NetworkTable(int team_number,
                                        std::string_view table_name,
                                        bool is_server_host) noexcept
    : table(nullptr) {
    nt::NetworkTableInstance inst = nt::NetworkTableInstance::GetDefault();
    if (is_server_host) {
        inst.StartServer();
    } else {
        inst.SetServerTeam(team_number);
        inst.StartClient4("cc4h_vision");
    }
    this->table = inst.GetTable(table_name);
}

cc4h_vision::NetworkTable& cc4h_vision::NetworkTable::get_subtable(
    std::string table_name) noexcept {
    auto [it, _] = subtables.try_emplace(
        std::move(table_name), std::make_unique<cc4h_vision::NetworkTable>(
                                   table->GetSubTable(table_name)));

    return *it->second;
}

cc4h_vision::NTEntry& cc4h_vision::NetworkTable::operator[](
    std::string key) noexcept {
    auto [it, _] = entries.try_emplace(std::move(key), key, table);
    return it->second;
}

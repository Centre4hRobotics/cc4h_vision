#include "cc4h_vision/network/network_tables.hpp"

#include <string>

#include "cc4h_vision/network/nt_entry.hpp"
#include "networktables/NetworkTableInstance.h"

cc4h_vision::NetworkTables::NetworkTables(unsigned int team_number,
                                          std::string table_name,
                                          bool server_host,
                                          std::string uniqueness) noexcept {
    nt::NetworkTableInstance inst = nt::NetworkTableInstance::GetDefault();
    if (server_host) {
        inst.StartServer();
    } else {
        inst.SetServerTeam(team_number);
        inst.StartClient4("cc4h_vision" + uniqueness);
    }
    table = inst.GetTable(table_name);
}

cc4h_vision::NTEntry& cc4h_vision::NetworkTables::operator[](
    std::string key) noexcept {
    auto [it, _] = entries.try_emplace(key, key, table);
    return it->second;
}

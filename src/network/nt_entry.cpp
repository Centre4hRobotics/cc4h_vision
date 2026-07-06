#include "cc4h_vision/network/nt_entry.hpp"

#include <cstddef>
#include <memory>
#include <type_traits>
#include <variant>
#include <vector>

#include "cc4h_vision/network/nt_templates.hpp"
#include "cc4h_vision/network/nt_type_map.hpp"
#include "networktables/NetworkTable.h"

cc4h_vision::NTEntry::NTEntry(std::string key,
                              std::shared_ptr<nt::NetworkTable> table) noexcept
    : key(key), table(table) {}

void cc4h_vision::NTEntry::operator=(
    const cc4h_vision::NTEntry::DataTypes& data) {
    set(data);
}

void cc4h_vision::NTEntry::set(const cc4h_vision::NTEntry::DataTypes& data) {
    if (!initialized_pub) {
        // get type
        std::visit(
            [this](const auto& v) {
                using CurrentType = std::decay_t<decltype(v)>;
                if constexpr (std::is_same_v<CurrentType,
                                             std::vector<std::byte>>) {
                    publisher =
                        (table.get()->*NTTypeMap<CurrentType>::get_topic)(key)
                            .Publish("raw");
                } else {
                    publisher =
                        (table.get()->*NTTypeMap<CurrentType>::get_topic)(key)
                            .Publish();
                }
            },
            data);
        initialized_pub = true;
    }
    std::visit(
        [this](auto& publisher, const auto& data) {
            using PubT = std::decay_t<decltype(publisher)>;
            using DataT = std::decay_t<decltype(data)>;

            if constexpr (std::is_invocable_v<decltype(&PubT::Set), PubT&,
                                              DataT>) {
                publisher.Set(data);
            } else if constexpr (std::is_convertible_v<
                                     DataT, typename PubT::ValueType>) {
                publisher.Set(static_cast<typename PubT::ValueType>(data));
            } else if constexpr (has_encode<NTTypeMap<DataT>>) {
                if constexpr (std::is_invocable_v<
                                  decltype(&PubT::Set), PubT&,
                                  typename NTTypeMap<DataT>::NetworkType>) {
                }
            }
        },
        publisher, data);
}

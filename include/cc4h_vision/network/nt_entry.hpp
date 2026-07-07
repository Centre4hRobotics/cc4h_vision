#ifndef NT_ENTRY_HPP
#define NT_ENTRY_HPP

#include <memory>
#include <string>
#include <variant>

#include "cc4h_vision/network/nt_templates.hpp"
#include "cc4h_vision/network/nt_type_map.hpp"
#include "networktables/NetworkTable.h"

namespace cc4h_vision {
struct NTEntry {
    using DataTypes = TableDataTypes;
    using PubTypes = PubLookup<DataTypes>::type;
    using SubTypes = SubLookup<DataTypes>::type;
    static_assert(all_types_impl<DataTypes>::requirements,
                  "Not all Network Table DataTypes are fully implemented!");

    std::string key;
    bool initialized_pub = false;
    PubTypes publisher;
    bool initialized_sub = false;
    SubTypes subscriber;
    std::shared_ptr<nt::NetworkTable> table;

    NTEntry(std::string_view key, std::shared_ptr<nt::NetworkTable>) noexcept;
    NTEntry& operator=(const DataTypes& data) noexcept;
    NTEntry& set(const DataTypes& data) noexcept;
    template <typename T>
        requires variant_contains_v<T, DataTypes>
    [[nodiscard]]
    operator T() const {
        return get<T>();
    }
    template <typename T>
        requires variant_contains_v<T, DataTypes>
    [[nodiscard]]
    T get() const {
        if (!initialized_sub) {
            subscriber =
                (table.get()->*NTTypeMap<T>::get_topic)(key).Subscribe();
        }
        return std::visit(
            [](auto& subscriber) -> T { return subscriber.Get(); }, subscriber);
    }
};
}  // namespace cc4h_vision

#endif  // NT_ENTRY_HPP

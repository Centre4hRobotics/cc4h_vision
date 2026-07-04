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
    // static_assert(all_types_impl<DataTypes>::v,
    //               "Not all Network Table DataTypes are implemented!");

    std::string key = "";
    bool initialized_pub = false;
    PubTypes publisher;
    bool initialized_sub = false;
    SubTypes subscriber;
    std::shared_ptr<nt::NetworkTable> table;

    NTEntry(std::string key, std::shared_ptr<nt::NetworkTable>) noexcept;
    void operator=(const DataTypes& data);
    void set(const DataTypes& data);
    template <typename T>
        requires variant_contains_v<T, DataTypes>
    operator T() const {
        return get<T>();
    }
    template <typename T>
        requires variant_contains_v<T, DataTypes>
    T get() const {
        if (!initialized_sub) {
            subscriber =
                (table.get()->*NTTypeMap<T>::get_topic)(key).Subscribe();
        }
        return std::visit([](auto& subscriber) { return subscriber.Get(); },
                          subscriber);
    }
};
}  // namespace cc4h_vision

#endif  // NT_ENTRY_HPP

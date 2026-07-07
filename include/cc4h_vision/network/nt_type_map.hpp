#ifndef NT_TYPE_MAP_HPP
#define NT_TYPE_MAP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <variant>
#include <vector>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "networktables/BooleanArrayTopic.h"
#include "networktables/BooleanTopic.h"
#include "networktables/DoubleArrayTopic.h"
#include "networktables/DoubleTopic.h"
#include "networktables/FloatArrayTopic.h"
#include "networktables/FloatTopic.h"
#include "networktables/IntegerArrayTopic.h"
#include "networktables/IntegerTopic.h"
#include "networktables/NetworkTable.h"
#include "networktables/RawTopic.h"
#include "networktables/StringArrayTopic.h"
#include "networktables/StringTopic.h"
namespace cc4h_vision {

// clang-format off
using TableDataTypes = std::variant<
    std::int64_t,
    std::vector<std::int64_t>,
    double,
    std::vector<double>,
    float,
    std::vector<float>,
    bool,
    std::vector<bool>,
    std::string,
    std::vector<std::string>,
    std::vector<std::byte>,
    Eigen::Vector3d,
    Eigen::Quaterniond,
    Eigen::Isometry3d
>;
// clang-format on

template <typename T>
struct NTTypeMap {};

template <>
struct NTTypeMap<std::int64_t> {
    static constexpr auto get_topic = &nt::NetworkTable::GetIntegerTopic;
    using Publisher = nt::IntegerPublisher;
    using Subscriber = nt::IntegerSubscriber;
};
template <>
struct NTTypeMap<std::vector<std::int64_t>> {
    static constexpr auto get_topic = &nt::NetworkTable::GetIntegerArrayTopic;
    using Publisher = nt::IntegerArrayPublisher;
    using Subscriber = nt::IntegerArraySubscriber;
};
template <>
struct NTTypeMap<double> {
    static constexpr auto get_topic = &nt::NetworkTable::GetDoubleTopic;
    using Publisher = nt::DoublePublisher;
    using Subscriber = nt::DoubleSubscriber;
};
template <>
struct NTTypeMap<std::vector<double>> {
    static constexpr auto get_topic = &nt::NetworkTable::GetDoubleArrayTopic;
    using Publisher = nt::DoubleArrayPublisher;
    using Subscriber = nt::DoubleArraySubscriber;
};
template <>
struct NTTypeMap<float> {
    static constexpr auto get_topic = &nt::NetworkTable::GetFloatTopic;
    using Publisher = nt::FloatPublisher;
    using Subscriber = nt::FloatSubscriber;
};
template <>
struct NTTypeMap<std::vector<float>> {
    static constexpr auto get_topic = &nt::NetworkTable::GetFloatArrayTopic;
    using Publisher = nt::FloatArrayPublisher;
    using Subscriber = nt::FloatArraySubscriber;
};
template <>
struct NTTypeMap<bool> {
    static constexpr auto get_topic = &nt::NetworkTable::GetBooleanTopic;
    using Publisher = nt::BooleanPublisher;
    using Subscriber = nt::BooleanSubscriber;
};
template <>
struct NTTypeMap<std::vector<bool>> {
    static constexpr auto get_topic = &nt::NetworkTable::GetBooleanArrayTopic;
    using Publisher = nt::BooleanArrayPublisher;
    using Subscriber = nt::BooleanArraySubscriber;
};
template <>
struct NTTypeMap<std::string> {
    static constexpr auto get_topic = &nt::NetworkTable::GetStringTopic;
    using Publisher = nt::StringPublisher;
    using Subscriber = nt::StringSubscriber;
};
template <>
struct NTTypeMap<std::vector<std::string>> {
    static constexpr auto get_topic = &nt::NetworkTable::GetStringArrayTopic;
    using Publisher = nt::StringArrayPublisher;
    using Subscriber = nt::StringArraySubscriber;
};
template <>
struct NTTypeMap<std::vector<std::byte>> {
    static constexpr auto get_topic = &nt::NetworkTable::GetRawTopic;
    using Publisher = nt::RawPublisher;
    using Subscriber = nt::RawSubscriber;
};
template <>
struct NTTypeMap<Eigen::Vector3d> {
    static constexpr auto get_topic = &nt::NetworkTable::GetDoubleArrayTopic;
    using NetworkType = std::vector<double>;
    static constexpr NetworkType encode(
        const Eigen::Vector3d& vector) noexcept {
        return {vector.x(), vector.y(), vector.z()};
    }
    using Publisher = nt::DoubleArrayPublisher;
    using Subscriber = nt::DoubleArraySubscriber;
};

template <>
struct NTTypeMap<Eigen::Quaterniond> {
    static constexpr auto get_topic = &nt::NetworkTable::GetDoubleArrayTopic;
    using NetworkType = std::vector<double>;
    static NetworkType encode(const Eigen::Quaterniond& quaternion) noexcept {
        return {quaternion.w(), quaternion.x(), quaternion.y(), quaternion.z()};
    }
    using Publisher = nt::DoubleArrayPublisher;
    using Subscriber = nt::DoubleArraySubscriber;
};

template <>
struct NTTypeMap<Eigen::Isometry3d> {
    static constexpr auto get_topic = &nt::NetworkTable::GetDoubleArrayTopic;
    using NetworkType = std::vector<double>;
    static NetworkType encode(const Eigen::Isometry3d& isometry) noexcept {
        Eigen::Quaterniond quaternion{isometry.rotation()};
        quaternion.normalize();

        return {isometry.translation().x(),
                isometry.translation().y(),
                isometry.translation().z(),
                quaternion.w(),
                quaternion.x(),
                quaternion.y(),
                quaternion.z()};
    }
    using Publisher = nt::DoubleArrayPublisher;
    using Subscriber = nt::DoubleArraySubscriber;
};
}  // namespace cc4h_vision

#endif  // NT_TYPE_MAP_HPP

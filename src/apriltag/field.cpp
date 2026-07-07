#include "cc4h_vision/apriltag/field.hpp"

#include <optional>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "nlohmann/json.hpp"

cc4h_vision::Field::Field(const nlohmann::json& json) noexcept {
    for (nlohmann::json tag : json["tags"]) {
        Eigen::Quaterniond rotation = {
            tag.value("/pose/rotation/quaternion/w"_json_pointer, 1.0),
            tag.value("/pose/rotation/quaternion/x"_json_pointer, 0.0),
            tag.value("/pose/rotation/quaternion/y"_json_pointer, 0.0),
            tag.value("/pose/rotation/quaternion/z"_json_pointer, 0.0)};
        Eigen::Vector3d translation = {
            tag.value("/pose/translation/x"_json_pointer, 0.0),
            tag.value("/pose/translation/y"_json_pointer, 0.0),
            tag.value("/pose/translation/z"_json_pointer, 0.0)};

        Eigen::Isometry3d pose = Eigen::Isometry3d::Identity();
        pose.linear() = rotation.toRotationMatrix();
        pose.translation() = translation;

        tags[tag.value("ID", 0)] = pose;
    }
}

std::optional<Eigen::Isometry3d> cc4h_vision::Field::operator[](
    unsigned int tag_id) const noexcept {
    if (tags.contains(tag_id)) {
        return tags.at(tag_id);
    }
    return std::nullopt;
}

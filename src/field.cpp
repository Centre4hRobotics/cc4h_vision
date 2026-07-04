#include "cc4h_vision/apriltag/field.hpp"

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "nlohmann/json.hpp"

cc4h_vision::Field::Field(const nlohmann::json& json) noexcept {
    for (nlohmann::json tag : json["tags"]) {
        Eigen::Quaterniond q = {
            tag["pose"]["rotation"]["quaternion"]["w"].get<double>(),
            tag["pose"]["rotation"]["quaternion"]["x"].get<double>(),
            tag["pose"]["rotation"]["quaternion"]["y"].get<double>(),
            tag["pose"]["rotation"]["quaternion"]["z"].get<double>()};
        Eigen::Vector3d t = {tag["pose"]["translation"]["x"].get<double>(),
                             tag["pose"]["translation"]["y"].get<double>(),
                             tag["pose"]["translation"]["z"].get<double>()};
        Eigen::Isometry3d pose = Eigen::Isometry3d::Identity();
        pose.linear() = q.toRotationMatrix();
        pose.translation() = t;

        tags[tag["ID"]] = pose;
    }
}

Eigen::Isometry3d cc4h_vision::Field::operator[](unsigned int i) const {
    return tags.at(i);
}

bool cc4h_vision::Field::has_tag(unsigned int i) const noexcept {
    return tags.contains(i);
}

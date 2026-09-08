#ifndef COORDINATE_TRANSFORM_HPP
#define COORDINATE_TRANSFORM_HPP

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/math/coordinate_system.hpp"
namespace cc4h_vision {

/**
 * @brief Helper class to help transform between coordinate systems
 * 
 */
class CoordinateTransform {
    Eigen::Matrix3d C;

public:
    [[nodiscard]]
    Eigen::Vector3d apply(const Eigen::Vector3d& vector) const noexcept;
    //[[nodiscard]]
    // cv::Point3d apply(const cv::Point3d& point) const noexcept;
    //[[nodiscard]]
    // cv::Vec3d apply(const cv::Vec3d& vector) const noexcept;
    [[nodiscard]]
    Eigen::Quaterniond apply(
        const Eigen::Quaterniond& quaternion) const noexcept;
    [[nodiscard]]
    Eigen::Matrix3d apply(const Eigen::Matrix3d& matrix) const noexcept;
    //[[nodiscard]]
    // cv::Matx33d apply(const cv::Matx33d& matrix) const noexcept;
    [[nodiscard]]
    Eigen::Isometry3d apply(const Eigen::Isometry3d& isometry) const noexcept;

    [[nodiscard]]
    static auto between(const CoordinateSystem& from,
                        const CoordinateSystem& to) noexcept
        -> CoordinateTransform;
};

}  // namespace cc4h_vision

#endif  // COORDINATE_TRANSFORM_HPP

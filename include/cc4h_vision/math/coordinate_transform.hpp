#ifndef COORDINATE_TRANSFORM_HPP
#define COORDINATE_TRANSFORM_HPP

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/math/coordinate_system.hpp"
namespace cc4h_vision {

class CoordinateTransform {
    Eigen::Matrix3d C;

public:
    Eigen::Vector3d apply(const Eigen::Vector3d& v) const noexcept;
    Eigen::Quaterniond apply(const Eigen::Quaterniond& v) const noexcept;
    Eigen::Matrix3d apply(const Eigen::Matrix3d& v) const noexcept;
    Eigen::Isometry3d apply(const Eigen::Isometry3d& v) const noexcept;

    static CoordinateTransform between(const CoordinateSystem& from,
                                       const CoordinateSystem& to) noexcept;
};

}  // namespace cc4h_vision

#endif  // COORDINATE_TRANSFORM_HPP

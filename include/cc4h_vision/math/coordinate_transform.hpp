#ifndef COORDINATE_TRANSFORM_HPP
#define COORDINATE_TRANSFORM_HPP

#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/math/coordinate_system.hpp"
namespace cc4h_vision {

class CoordinateTransform {
    Eigen::Matrix3d C;

public:
    Eigen::Vector3d apply(const Eigen::Vector3d& v) const noexcept;
    cv::Point3d apply(const cv::Point3d& v) const noexcept;
    cv::Vec3d apply(const cv::Vec3d& v) const noexcept;
    Eigen::Quaterniond apply(const Eigen::Quaterniond& v) const noexcept;
    Eigen::Matrix3d apply(const Eigen::Matrix3d& v) const noexcept;
    cv::Matx33d apply(const cv::Matx33d& v) const noexcept;
    Eigen::Isometry3d apply(const Eigen::Isometry3d& v) const noexcept;

    static CoordinateTransform between(const CoordinateSystem& from,
                                       const CoordinateSystem& to) noexcept;
};

}  // namespace cc4h_vision

#endif  // COORDINATE_TRANSFORM_HPP

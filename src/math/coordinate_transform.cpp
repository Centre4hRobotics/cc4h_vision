#include "cc4h_vision/math/coordinate_transform.hpp"

#include <opencv2/core/eigen.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>

#include "Eigen/Core"

Eigen::Vector3d cc4h_vision::CoordinateTransform::apply(
    const Eigen::Vector3d& v) const noexcept {
    return C * v;
}
cv::Point3d cc4h_vision::CoordinateTransform::apply(
    const cv::Point3d& v) const noexcept {
    cv::Matx33d cv_C;
    cv::eigen2cv(C, cv_C);
    return cv_C * v;
}
cv::Vec3d cc4h_vision::CoordinateTransform::apply(
    const cv::Vec3d& v) const noexcept {
    cv::Matx33d cv_C;
    cv::eigen2cv(C, cv_C);
    return cv_C * v;
}
Eigen::Quaterniond cc4h_vision::CoordinateTransform::apply(
    const Eigen::Quaterniond& q) const noexcept {
    Eigen::Quaterniond Cq{C};
    return (Cq * q * Cq.conjugate()).normalized();
}
Eigen::Matrix3d cc4h_vision::CoordinateTransform::apply(
    const Eigen::Matrix3d& m) const noexcept {
    return (C * m * C.transpose());
}
cv::Matx33d cc4h_vision::CoordinateTransform::apply(
    const cv::Matx33d& m) const noexcept {
    cv::Matx33d cv_C;
    cv::eigen2cv(C, cv_C);
    return (cv_C * m * cv_C.t());
}
Eigen::Isometry3d cc4h_vision::CoordinateTransform::apply(
    const Eigen::Isometry3d& i) const noexcept {
    Eigen::Isometry3d out = Eigen::Isometry3d::Identity();
    out.linear() = (C * i.linear() * C.transpose());
    out.translation() = C * i.translation();
    return out;
}

cc4h_vision::CoordinateTransform cc4h_vision::CoordinateTransform::between(
    const CoordinateSystem& from, const CoordinateSystem& to) noexcept {
    CoordinateTransform out{};

    out.C = to.basis * from.basis.transpose();

    return out;
}

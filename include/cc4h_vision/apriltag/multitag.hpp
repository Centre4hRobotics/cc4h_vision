#ifndef MULTITAG_HPP
#define MULTITAG_HPP

#include <expected>
#include <opencv2/core/mat.hpp>
#include <optional>

#include "Eigen/Geometry"
#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/apriltag/exceptions.hpp"
#include "cc4h_vision/camera/camera.hpp"

namespace cc4h_vision {

class MultiTagPoseEstimator {
    const Camera& camera;
    std::optional<Eigen::Isometry3d> old_pose;

public:
    MultiTagPoseEstimator(const Camera&) noexcept;
    std::expected<Eigen::Isometry3d, PoseEstimationException> operator()(
        const std::vector<AprilTag>& tags) noexcept;
};
}  // namespace cc4h_vision

#endif

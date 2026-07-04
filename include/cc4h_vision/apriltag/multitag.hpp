#ifndef MULTITAG_HPP
#define MULTITAG_HPP

#include <opencv2/core/mat.hpp>
#include <optional>

#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/camera.hpp"

namespace cc4h_vision {

class MultiTagPoseEstimator {
    const Camera& camera;
    cv::Vec3d rvec, tvec;
    bool valid_vecs;

public:
    MultiTagPoseEstimator(const Camera&) noexcept;
    std::optional<Eigen::Isometry3d> operator()(
        const std::vector<AprilTag>& tags) noexcept;
};
}  // namespace cc4h_vision

#endif

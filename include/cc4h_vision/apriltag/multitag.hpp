#ifndef CC4H_MULTITAG_HPP
#define CC4H_MULTITAG_HPP

#include <expected>
#include <opencv2/core/mat.hpp>
#include <optional>

#include "Eigen/Geometry"
#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/exceptions.hpp"

namespace cc4h_vision {

class MultiTagPoseEstimator {
    CameraCalibration camera_calibration;

public:
    /**
     * @brief Constructs a MultiTagPoseEstimator from a camera's calibration.
     * @param camera_calibration The calibration of the camera used to generate
     * the AprilTags given.
     */
    MultiTagPoseEstimator(const CameraCalibration& camera_calibration) noexcept;

    /**
     * @brief Estimates the pose of the camera in the world from a given list of
     * AprilTags.
     * @param tags
     * @returns
     */
    [[nodiscard]]
    auto operator()(const std::vector<AprilTag>& tags) const noexcept
        -> std::expected<Eigen::Isometry3d, PoseEstimationException>;
};
}  // namespace cc4h_vision

#endif  // CC4H_MULTITAG_HPP

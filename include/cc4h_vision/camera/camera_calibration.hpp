#ifndef CC4H_CAMERA_CALIBRATION_HPP
#define CC4H_CAMERA_CALIBRATION_HPP

#include <Eigen/Core>
#include <nlohmann/json.hpp>

#include "cc4h_vision/camera/frame.hpp"

namespace cc4h_vision {

/**
 * @brief Represents the calibration data of a camera.
 */
struct CameraCalibration {
    /**
     * @brief The resolution of the camera. (x,y)
     */
    Resolution resolution;

    /**
     * @brief The intrinsics matrix of the camera.
     * @see https://ksimek.github.io/2013/08/13/intrinsic
     */
    Eigen::Matrix3d intrinsic;
    Eigen::RowVectorXd distortion;
    unsigned int rotation;

    /**
     * @brief Constructs a camera's calibration from a JSON profile
     */
    explicit CameraCalibration(const nlohmann::json& camera_profile) noexcept;
};

}  // namespace cc4h_vision

#endif  // CC4H_CAMERA_CALIBRATION_HPP

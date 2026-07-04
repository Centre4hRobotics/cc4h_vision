#ifndef CAMERA_CALIBRATION_HPP
#define CAMERA_CALIBRATION_HPP

#include <opencv2/core/hal/interface.h>

#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>

#include "cc4h_vision/camera/resolution.hpp"
#include "nlohmann/json.hpp"

namespace cc4h_vision {

/**
 * Represents the calibration data of a camera.
 */
struct CameraCalibration {
    /**
     * The resolution of the camera. (x,y)
     */
    Resolution resolution;
    /**
     * The intrinsics matrix of the camera.
     * @see https://ksimek.github.io/2013/08/13/intrinsic
     */
    cv::Matx33d intrinsic;
    cv::Mat distortion;
    unsigned int rotation;

    /**
     * Constructs an ideal camera's calibration with no distortion
     */
    CameraCalibration() noexcept;
    /**
     * Constructs a camera's calibration from a JSON profile
     */
    CameraCalibration(const nlohmann::json& camera_profile) noexcept;
};

}  // namespace cc4h_vision

#endif  // CAMERA_CALIBRATION_HPP

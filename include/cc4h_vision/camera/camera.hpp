#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>

#include "Eigen/Geometry"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/camera/frame.hpp"
#include "cc4h_vision/cameras/variants.hpp"
#include "nlohmann/json.hpp"

namespace cc4h_vision {

/**
 * @brief Represents a generic camera
 * @tparam CaptureType Which type of camera capture to use.
 */
class Camera {
private:
    CaptureVariant capture;
    const bool color;
    Frame raw_frame;
    Frame gray_frame;
    const CameraCalibration calibration;
    const unsigned int rotate_dist;

public:
    Eigen::Isometry3d pose;
    /**
     * @brief Creates a camera.
     * @param calibration The calibration of the camera.
     * @param rotation How far the image has to be rotated coutnerclockwise to
     * be right-side-up.
     * @param capture_settings A pointer to the capture used by this camera.
     */
    Camera(const CameraCalibration& calibration, unsigned int rotation,
           const nlohmann::json& capture_settings) noexcept;

    /**
     * @brief Gets new frames from the camera.
     */
    void update() noexcept;
    /**
     * @brief Gets the raw frame from the camera
     * @returns The raw frame from the camera
     */
    Frame& get_raw_frame() noexcept;
    /**
     * @brief Get the grayscale frame from the camera
     * @returns The grayscale frame from the camera
     */
    Frame& get_gray_frame() noexcept;
    /**
     * @brief Get the raw frame from the camera
     * @returns The raw frame from the camera
     */
    const Frame& get_raw_frame() const noexcept;
    /**
     * @brief Get the grayscale frame from the camera
     * @returns The grayscale frame from the camera
     */
    const Frame& get_gray_frame() const noexcept;
    /**
     * @brief Rotate the image to be right-side up
     * @warning This *__MUST__* be done *__AFTER__* all image processing.
     */
    void rotate_frame() noexcept;

    const CameraCalibration& get_calibration() const noexcept;
};

}  // namespace cc4h_vision

#endif

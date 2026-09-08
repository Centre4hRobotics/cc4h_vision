#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <memory>
#include <nlohmann/json.hpp>

#include "Eigen/Geometry"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/camera/capture.hpp"
#include "cc4h_vision/camera/frame.hpp"

namespace cc4h_vision {

/**
 * @brief Represents a generic camera
 * @tparam CaptureType Which type of camera capture to use.
 */
class Camera {
private:
    CameraCalibration calibration;
    Eigen::Isometry3d pose;
    Frame gray_frame;
    std::unique_ptr<Capture> capture;
    unsigned int rotate_dist;
    int index;
    bool color;
    Frame raw_frame;

public:
    /**
     * @brief Creates a camera.
     * @param calibration The calibration of the camera.
     * @param rotation How far the image has to be rotated coutnerclockwise to
     * be right-side-up.
     * @param capture_settings A pointer to the capture used by this camera.
     */
    Camera(CameraCalibration calibration, unsigned int rotation, int index,
           const nlohmann::json& capture_settings,
           Eigen::Isometry3d pose = Eigen::Isometry3d::Identity()) noexcept;

    /**
     * @brief Gets new frames from the camera.
     */
    void update() noexcept;
    /**
     * @brief Gets the raw frame from the camera
     * @returns The raw frame from the camera
     */
    [[nodiscard]]
    Frame& get_raw_frame() noexcept;
    /**
     * @brief Get the grayscale frame from the camera
     * @returns The grayscale frame from the camera
     */
    [[nodiscard]]
    Frame& get_gray_frame() noexcept;
    /**
     * @brief Get the raw frame from the camera
     * @returns The raw frame from the camera
     */
    [[nodiscard]]
    const Frame& get_raw_frame() const noexcept;
    /**
     * @brief Get the grayscale frame from the camera
     * @returns The grayscale frame from the camera
     */
    [[nodiscard]]
    const Frame& get_gray_frame() const noexcept;
    /**
     * @brief Rotate the image to be right-side up
     * @warning This *__MUST__* be done *__AFTER__* all image processing.
     */
    void rotate_frame() noexcept;

    [[nodiscard]] auto get_calibration() const noexcept
        -> const CameraCalibration&;

    /**
     * @brief Get the pose from camera to object
     * @note This brief is unverified and may contain inaccurate details
     * 
     * @return const Eigen::Isometry3d& 
     */
    [[nodiscard]]
    const Eigen::Isometry3d& get_pose() const noexcept;

    [[nodiscard]]
    int get_index() const noexcept;
};

}  // namespace cc4h_vision

#endif

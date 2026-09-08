#ifndef CC4H_APRILTAG_HPP
#define CC4H_APRILTAG_HPP

#include <array>
#include <expected>
#include <optional>

#include "Eigen/Geometry"
#include "cc4h_vision/apriltag/field.hpp"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/camera/colors.hpp"
#include "cc4h_vision/camera/frame.hpp"
#include "cc4h_vision/exceptions.hpp"

extern "C" {
#include "apriltag/apriltag.h"
}

namespace cc4h_vision {

class AprilTagDetector;  // Forward declaration of AprilTagDetector to avoid
                         // circular includes

class AprilTag {
    friend AprilTagDetector;

public:
    static Field field;   // The Field containing global poses.
    unsigned int id = 0;  // The AprilTag's ID.
    std::optional<Eigen::Isometry3d>
        camera_to_tag;  // The transform from the camera to the AprilTag. This
                        // is only initialized by calculate_camera_to_tag().
    std::optional<Eigen::Isometry3d>
        global_pose;  // The global/field pose of the AprilTag. May be
                      // `std::nullopt`.
    std::array<Eigen::Vector2d, 4>
        corners{};  // The corners of the AprilTag in image coordinates
                    // (undistorted, counter-clockwise from bottom left)
    Eigen::Vector2d center;  // The center of the AprilTag in image coordinates

    /**
     * @brief Constructs an AprilTag from a detection.
     * @param detection The detection containing important data, given by the
     * AprilTag3 library.
     */
    AprilTag(const apriltag_detection_t* detection) noexcept;

    /**
     * @brief Draws the outline of the AprilTag on a given image.
     * @param frame The image to draw on. Must have the same resolution as the
     * image this tag was detected from.
     * @param color The color to draw the outline in.
     */
    void draw(Frame& frame, const Color& color) const noexcept;

    /**
     * @brief Calculates the transformation from the camera to the AprilTag.
     * @param calibration
     */
    auto calculate_camera_to_tag(const CameraCalibration& calibration) noexcept
        -> std::expected<Eigen::Isometry3d, PoseEstimationException>;
};

}  // namespace cc4h_vision

#endif  // CC4H_APRILTAG_HPP

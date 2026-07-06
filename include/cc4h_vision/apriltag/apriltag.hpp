#ifndef APRILTAG_HPP
#define APRILTAG_HPP

#include <array>
#include <expected>
#include <optional>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/apriltag/exceptions.hpp"
#include "cc4h_vision/apriltag/field.hpp"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/camera/colors.hpp"
#include "cc4h_vision/camera/frame.hpp"

extern "C" {
#include "apriltag.h"
}

namespace cc4h_vision {

class AprilTagDetector;  // Forward declaration of AprilTagDetector to avoid
                         // circular includes

struct DetectionDestroy {
    void operator()(apriltag_detection_t* p) const noexcept;
};

class AprilTag {
    friend AprilTagDetector;

public:
    static Field field;
    unsigned int id = 0;
    std::optional<Eigen::Isometry3d> camera_to_tag;
    std::optional<Eigen::Isometry3d> global_pose;
    std::array<Eigen::Vector2d, 4> corners{};
    Eigen::Vector2i center;

public:
    AprilTag(apriltag_detection_t* det) noexcept;

    void draw(Frame& frame, const Color& color) const noexcept;

    std::expected<Eigen::Isometry3d, PoseEstimationException>
    calculate_camera_to_tag(const CameraCalibration& calibration) noexcept;

    auto operator<=>(const AprilTag& other) const noexcept {
        return id <=> other.id;
    }
};

}  // namespace cc4h_vision

#endif

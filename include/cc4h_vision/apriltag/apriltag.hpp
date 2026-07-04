#ifndef APRILTAG_HPP
#define APRILTAG_HPP

#include "Eigen/Core"
#include "Eigen/Geometry"
extern "C" {
#include "apriltag.h"
}

#include <array>

#include "cc4h_vision/apriltag/field.hpp"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/camera/colors.hpp"
#include "cc4h_vision/camera/frame.hpp"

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
    Eigen::Isometry3d camera_to_tag;
    bool has_global_pose = false;
    Eigen::Isometry3d global_pose;
    std::array<Eigen::Vector2d, 4> corners{};
    Eigen::Vector2i center;

private:
    apriltag_detection_t detection;

public:
    AprilTag(apriltag_detection_t* det) noexcept;
    AprilTag(const AprilTag& other) noexcept;
    AprilTag(AprilTag&& original) noexcept;
    AprilTag& operator=(AprilTag&& original) noexcept;
    AprilTag& operator=(const AprilTag& other) noexcept;
    ~AprilTag() noexcept;

    void draw(Frame& frame, const Color& color) const noexcept;

    Eigen::Isometry3d calculate_camera_to_tag(
        const CameraCalibration& calibration) noexcept;

    auto operator<=>(const AprilTag& other) const noexcept {
        return id <=> other.id;
    }
};

}  // namespace cc4h_vision

#endif

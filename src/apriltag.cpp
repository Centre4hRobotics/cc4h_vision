#include "cc4h_vision/apriltag/apriltag.hpp"

#include <common/matd.h>

#include <array>
#include <opencv2/calib3d.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>
#include <utility>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/camera/colors.hpp"
#include "cc4h_vision/math/coordinate_system.hpp"
#include "cc4h_vision/math/coordinate_transform.hpp"

extern "C" {
#include "apriltag.h"
#include "apriltag_pose.h"
}

#include "cc4h_vision/camera/camera_calibration.hpp"

cc4h_vision::AprilTag::AprilTag(apriltag_detection_t* det) noexcept
    : id(det->id) {
    detection = *det;
    detection.H = matd_copy(det->H);

    corners = {Eigen::Vector2d{detection.p[0][0], detection.p[0][1]},
               Eigen::Vector2d{detection.p[1][0], detection.p[1][1]},
               Eigen::Vector2d{detection.p[2][0], detection.p[2][1]},
               Eigen::Vector2d{detection.p[3][0], detection.p[3][1]}};
    center = {detection.c[0], detection.c[1]};
}

cc4h_vision::AprilTag::AprilTag(AprilTag&& original) noexcept
    : id(original.id),
      corners(std::move(original.corners)),
      has_global_pose(original.has_global_pose),
      global_pose(std::move(original.global_pose)),
      camera_to_tag(std::move(original.camera_to_tag)),
      center(std::move(original.center)),
      detection(std::move(original.detection)) {
    original.detection.H = nullptr;
}

cc4h_vision::AprilTag::AprilTag(const AprilTag& other) noexcept
    : id(other.id),
      corners(other.corners),
      has_global_pose(other.has_global_pose),
      global_pose(other.global_pose),
      camera_to_tag(other.camera_to_tag),
      center(other.center),
      detection(other.detection) {
    detection.H = matd_copy(other.detection.H);
}

cc4h_vision::AprilTag& cc4h_vision::AprilTag::operator=(
    const cc4h_vision::AprilTag& other) noexcept {
    id = other.id;
    corners = other.corners;
    has_global_pose = other.has_global_pose;
    global_pose = other.global_pose;
    camera_to_tag = other.camera_to_tag;
    center = other.center;
    detection = other.detection;
    detection.H = matd_copy(other.detection.H);
    return *this;
}

cc4h_vision::AprilTag& cc4h_vision::AprilTag::operator=(
    cc4h_vision::AprilTag&& original) noexcept {
    id = original.id;
    corners = std::move(original.corners);
    has_global_pose = original.has_global_pose;
    global_pose = std::move(original.global_pose);
    camera_to_tag = std::move(original.camera_to_tag);
    center = std::move(original.center);
    detection = std::move(original.detection);
    original.detection.H = nullptr;
    return *this;
}

cc4h_vision::AprilTag::~AprilTag() noexcept { matd_destroy(detection.H); }

void cc4h_vision::AprilTag::draw(cc4h_vision::Frame& image,
                                 const Color& color) const noexcept {
    for (int i = 0; i < 4; i++) {
        cv::line(image.data,
                 {static_cast<int>(corners[i].x()),
                  static_cast<int>(corners[i].y())},
                 {static_cast<int>(corners[i == 3 ? 0 : i + 1].x()),
                  static_cast<int>(corners[i == 3 ? 0 : i + 1].y())},
                 {color.b, color.g, color.r, color.a});
    }
}

Eigen::Isometry3d cc4h_vision::AprilTag::calculate_camera_to_tag(
    const cc4h_vision::CameraCalibration& calibration) noexcept {
    // Undistort image points

    std::array<cv::Point2d, 4> distorted_corners = {
        cv::Point2d{static_cast<double>(corners[0].x()),
                    static_cast<double>(corners[0].y())},
        cv::Point2d{static_cast<double>(corners[1].x()),
                    static_cast<double>(corners[1].y())},
        cv::Point2d{static_cast<double>(corners[2].x()),
                    static_cast<double>(corners[2].y())},
        cv::Point2d{static_cast<double>(corners[3].x()),
                    static_cast<double>(corners[3].y())}};

    std::array<cv::Point2d, 4> undistorted_corners{};

    cv::undistortPoints(distorted_corners, undistorted_corners,
                        calibration.intrinsic, calibration.distortion,
                        cv::noArray(), cv::noArray());

    for (unsigned int i = 0; i < 4; i++) {
        detection.p[i][0] = undistorted_corners[i].x;
        detection.p[i][1] = undistorted_corners[i].y;
    }

    apriltag_detection_info_t info{.det = &detection,
                                   .tagsize = 0.1651,
                                   .fx = 1,
                                   .fy = 1,
                                   .cx = 0,
                                   .cy = 0};
    apriltag_pose_t pose;
    double err = estimate_tag_pose(&info, &pose);

    Eigen::Map<Eigen::Vector3d> translation_map{pose.t->data};
    Eigen::Map<Eigen::Matrix<double, 3, 3, Eigen::RowMajor>> rotation_map{
        pose.R->data};

    camera_to_tag.setIdentity();
    camera_to_tag.linear() = rotation_map;
    camera_to_tag.translation() = translation_map;

    matd_destroy(pose.R);
    matd_destroy(pose.t);

    static cc4h_vision::CoordinateTransform transform =
        cc4h_vision::CoordinateTransform::between(
            cc4h_vision::CoordinateSystem::EDN,
            cc4h_vision::CoordinateSystem::NWU);

    camera_to_tag = transform.apply(camera_to_tag);

    return camera_to_tag;
}

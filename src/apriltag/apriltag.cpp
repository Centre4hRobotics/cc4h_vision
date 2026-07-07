#include "cc4h_vision/apriltag/apriltag.hpp"

#include <common/matd.h>

#include <array>
#include <expected>
#include <iostream>
#include <opencv2/calib3d.hpp>
#include <opencv2/core.hpp>
#include <opencv2/core/eigen.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>
#include <optional>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/camera/colors.hpp"
#include "cc4h_vision/exceptions.hpp"
#include "cc4h_vision/math/coordinate_system.hpp"
#include "cc4h_vision/math/coordinate_transform.hpp"

extern "C" {
#include "apriltag.h"
}

cc4h_vision::AprilTag::AprilTag(const apriltag_detection_t* det) noexcept
    : id(det->id), global_pose(std::nullopt), camera_to_tag(std::nullopt) {
    corners = {Eigen::Vector2d{det->p[0][0], det->p[0][1]},
               Eigen::Vector2d{det->p[1][0], det->p[1][1]},
               Eigen::Vector2d{det->p[2][0], det->p[2][1]},
               Eigen::Vector2d{det->p[3][0], det->p[3][1]}};
    center = {det->c[0], det->c[1]};
}

void cc4h_vision::AprilTag::draw(cc4h_vision::Frame& frame,
                                 const Color& color) const noexcept {
    for (int i = 0; i < 4; i++) {
        cv::line(frame.data,
                 {static_cast<int>(corners.at(i).x()),
                  static_cast<int>(corners.at(i).y())},
                 {static_cast<int>(corners.at(i == 3 ? 0 : i + 1).x()),
                  static_cast<int>(corners.at(i == 3 ? 0 : i + 1).y())},
                 {color.blue, color.green, color.red, color.alpha});
    }
}

std::expected<Eigen::Isometry3d, cc4h_vision::PoseEstimationException>
cc4h_vision::AprilTag::calculate_camera_to_tag(
    const cc4h_vision::CameraCalibration& calibration) noexcept {
    // Undistort image points

    std::array<cv::Point2d, 4> distorted_corners = {
        cv::Point2d{corners[0].x(), corners[0].y()},
        cv::Point2d{corners[1].x(), corners[1].y()},
        cv::Point2d{corners[2].x(), corners[2].y()},
        cv::Point2d{corners[3].x(), corners[3].y()}};

    const cc4h_vision::CoordinateTransform nwu_to_edn =
        cc4h_vision::CoordinateTransform::between(
            cc4h_vision::CoordinateSystem::NWU,
            cc4h_vision::CoordinateSystem::EDN);
    const double half_tag = 0.1651 / 2;
    const std::array<cv::Point3d, 4> corner_positions = {
        nwu_to_edn.apply(cv::Point3d{0.0, -half_tag, -half_tag}),
        nwu_to_edn.apply(cv::Point3d{0.0, +half_tag, -half_tag}),
        nwu_to_edn.apply(cv::Point3d{0.0, +half_tag, +half_tag}),
        nwu_to_edn.apply(cv::Point3d{0.0, -half_tag, +half_tag}),
    };

    cv::Vec3d rvec;
    cv::Vec3d tvec;
    try {
        std::vector<cv::Vec3d> rvecs;
        std::vector<cv::Vec3d> tvecs;

        int poses = cv::solvePnPGeneric(
            corner_positions, distorted_corners, calibration.intrinsic,
            calibration.distortion, rvecs, tvecs, false, cv::SOLVEPNP_IPPE);

        if (poses != 2) {
            return std::unexpected(
                cc4h_vision::PoseEstimationException::SOLVEPNP_FAILED);
        }

        cv::Matx33d rotation;
        cv::Rodrigues(rvecs[0], rotation);
        if (rotation(2, 2) < 0) {
            rvec = rvecs[1];
            tvec = tvecs[1];
        } else {
            rvec = rvecs[0];
            tvec = tvecs[0];
        }

        bool ret = cv::solvePnP(corner_positions, distorted_corners,
                                calibration.intrinsic, calibration.distortion,
                                rvec, tvec, true, cv::SOLVEPNP_ITERATIVE);

        if (!ret) {
            return std::unexpected(
                cc4h_vision::PoseEstimationException::SOLVEPNP_FAILED);
        }
    } catch (const cv::Exception& e) {
        std::cerr << e.what() << std::endl;
        return std::unexpected(
            cc4h_vision::PoseEstimationException::SOLVEPNP_CRASH);
    }

    cv::Matx33d rmat;
    cv::Rodrigues(rvec, rmat);

    Eigen::Matrix3d rotation;
    Eigen::Vector3d translation;
    cv::cv2eigen(rmat, rotation);
    cv::cv2eigen(tvec, translation);

    Eigen::Isometry3d tag_to_camera = Eigen::Isometry3d::Identity();
    tag_to_camera.linear() = rotation;
    tag_to_camera.translation() = translation;

    static const cc4h_vision::CoordinateTransform edn_to_nwu =
        cc4h_vision::CoordinateTransform::between(
            cc4h_vision::CoordinateSystem::EDN,
            cc4h_vision::CoordinateSystem::NWU);

    camera_to_tag = edn_to_nwu.apply(tag_to_camera);

    return *camera_to_tag;
}

#include "test.hpp"

#include <algorithm>
#include <array>
#include <format>
#include <opencv2/calib3d.hpp>
#include <opencv2/core/eigen.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <stdexcept>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/camera.hpp"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/math/coordinate_system.hpp"
#include "cc4h_vision/math/coordinate_transform.hpp"
#include "common/matd.h"
#include "nlohmann/json.hpp"

cc4h_vision::Camera cc4h_vision::testing::mock_camera(
    const Eigen::Isometry3d& pose) {
    std::string capture_settings = R"(
    {
        "type": "virtual",
        "color": false,
        "resolution": {
            "x": 1280,
            "y": 800
        }
    })";
    nlohmann::json capture_json = nlohmann::json::parse(capture_settings);

    std::string calibration_settings = R"(
    {
        "resolution": {
            "x": 1280,
            "y": 800
        },
        "intrinsics": {
            "Fx": 1000,
            "Fy": 1000,
            "Cx": 640,
            "Cy": 400
        },
        "distortion": [ 0, 0, 0, 0, 0 ],
        "rotation": 0
    })";
    nlohmann::json calibration_json =
        nlohmann::json::parse(calibration_settings);
    cc4h_vision::CameraCalibration calibration{calibration_json};

    cc4h_vision::Camera cam{calibration, 0, 0, capture_json, pose};

    return cam;
}

cc4h_vision::AprilTag cc4h_vision::testing::mock_tag(
    const Eigen::Isometry3d& tag_pose, const cc4h_vision::Camera& camera,
    unsigned int tag_id) {
    apriltag_detection_t det;

    det.id = static_cast<int>(tag_id);

    const double half_tag = 0.1651 / 2;
    std::array<Eigen::Vector3d, 4> world_corners = {
        // THIS IS IN NWU
        tag_pose * Eigen::Vector3d{0, -half_tag, -half_tag},
        tag_pose * Eigen::Vector3d{0, +half_tag, -half_tag},
        tag_pose * Eigen::Vector3d{0, +half_tag, +half_tag},
        tag_pose * Eigen::Vector3d{0, -half_tag, +half_tag}};

    std::array<cv::Point2d, 4> image_corners{};

    Eigen::Vector2d center{0, 0};
    for (int i = 0; i < 4; i++) {
        Eigen::Vector2d corner =
            world_to_cam_point(world_corners.at(i), camera);

        det.p[i][0] = corner.x();
        det.p[i][1] = corner.y();

        image_corners.at(i) = {corner.x(), corner.y()};

        center += corner;
    }

    center /= 4;
    det.c[0] = center.x();
    det.c[1] = center.y();

    det.decision_margin = 100;
    det.hamming = 0;

    // clang-format off
    const std::array<cv::Point2d, 4> ideal_corners = {
        cv::Point2d{-1.0, 1.0},
        cv::Point2d{1.0, 1.0},
        cv::Point2d{1.0, -1.0},
        cv::Point2d{-1.0, -1.0}};
    // clang-tidy on

    cc4h_vision::AprilTag tag = cc4h_vision::AprilTag{&det};

    tag.global_pose = tag_pose;

    return tag;
}

Eigen::Vector2d cc4h_vision::testing::world_to_cam_point(
    const Eigen::Vector3d& point, const cc4h_vision::Camera& camera) {
    const cc4h_vision::CoordinateTransform nwu_to_edn =
        cc4h_vision::CoordinateTransform::between(
            cc4h_vision::CoordinateSystem::NWU,
            cc4h_vision::CoordinateSystem::EDN);

    Eigen::Vector3d point_in_cam = camera.get_pose().inverse() * point;

    Eigen::Vector3d edn_point = nwu_to_edn.apply(point_in_cam);

    std::array<cv::Point3d, 1> cv_point = {
        cv::Point3d{edn_point.x(), edn_point.y(), edn_point.z()}};

    cv::Vec3d rvec{};
    cv::Vec3d tvec{};
    std::array<cv::Point2d, 1> image_point;

    cv::projectPoints(cv_point, rvec, tvec, camera.get_calibration().intrinsic,
                      camera.get_calibration().distortion, image_point);

    return {image_point[0].x, image_point[0].y};
}

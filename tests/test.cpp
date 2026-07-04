#include "test.hpp"

#include <array>
#include <format>
#include <opencv2/calib3d.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <stdexcept>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/camera.hpp"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/math/coordinate_system.hpp"
#include "common/matd.h"
#include "nlohmann/json.hpp"

cc4h_vision::Camera cc4h_vision::testing::mock_camera(Eigen::Isometry3d pose) {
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

    cc4h_vision::Camera cam{calibration, 0, capture_json};
    cam.pose = pose;

    return cam;
}

cc4h_vision::AprilTag cc4h_vision::testing::mock_tag(
    Eigen::Isometry3d tag_pose, const cc4h_vision::Camera& camera,
    unsigned int tag_id) {
    apriltag_detection_t det;

    det.id = tag_id;

    const double half_tag = 0.1651 / 2;
    const std::array<Eigen::Vector3d, 4> corner_positions = {
        // THIS IS IN NWU
        Eigen::Vector3d{0, half_tag, half_tag},
        Eigen::Vector3d{0, -half_tag, half_tag},
        Eigen::Vector3d{0, -half_tag, -half_tag},
        Eigen::Vector3d{0, half_tag, -half_tag}};

    std::array<cv::Point2d, 4> image_corners{};

    Eigen::Vector2d center{0, 0};
    for (int i = 0; i < 4; i++) {
        const Eigen::Vector2d corner =
            world_to_cam_point(tag_pose * corner_positions[i], camera);

        det.p[i][0] = corner.x();
        det.p[i][1] = corner.y();

        image_corners[i] = {corner.x(), corner.y()};

        center += corner;
    }

    center /= 4;
    det.c[0] = center.x();
    det.c[1] = center.y();

    det.decision_margin = 100;
    det.hamming = 0;

    const std::array<cv::Point2d, 4> ideal_corners = {
        cv::Point2d{-1, 1}, cv::Point2d{1, 1}, cv::Point2d{1, -1},
        cv::Point2d{-1, -1}};

    cv::Mat H_opencv = cv::findHomography(ideal_corners, image_corners);
    if (H_opencv.empty()) {
        throw std::runtime_error(std::format(
            "Homography matrix empty!\nScreen Corners: [({}, {}), ({}, {}), "
            "({}, {}), ({}, {})]",
            image_corners[0].x, image_corners[0].y, image_corners[1].x,
            image_corners[1].y, image_corners[2].x, image_corners[2].y,
            image_corners[3].x, image_corners[3].y));
    }

    det.H = matd_create(3, 3);

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            // Row-major indexing formula: index = row * num_columns + column
            det.H->data[r * 3 + c] = H_opencv.at<double>(r, c);
        }
    }

    cc4h_vision::AprilTag tag = cc4h_vision::AprilTag{&det};
    tag.global_pose = tag_pose;
    tag.has_global_pose = true;
    matd_destroy(det.H);

    return tag;
}

Eigen::Vector2d cc4h_vision::testing::world_to_cam_point(
    Eigen::Vector3d point, const cc4h_vision::Camera& camera) {
    cc4h_vision::CoordinateTransform transform =
        cc4h_vision::CoordinateTransform::between(
            cc4h_vision::CoordinateSystem::NWU,
            cc4h_vision::CoordinateSystem::EDN);

    Eigen::Isometry3d edn_cam_pose = transform.apply(camera.pose);
    Eigen::Vector3d edn_world_point = transform.apply(point);

    Eigen::Isometry3d world_to_cam_transform = edn_cam_pose;  //.inverse();

    Eigen::Vector3d point_in_cam = world_to_cam_transform * edn_world_point;

    if (point_in_cam.z() <= 0) {
        throw std::runtime_error(std::format(
            "World point behind camera!\nEDN Point: "
            "{}\nCamera Position: {}\nPiC: {}",
            edn_world_point, edn_cam_pose.translation(), point_in_cam));
    }

    cv::Matx33d K = camera.get_calibration().intrinsic;

    double x = point_in_cam.x() / point_in_cam.z();
    double y = point_in_cam.y() / point_in_cam.z();

    double u = (K(0, 0) * x + K(0, 2));
    double v = (K(1, 1) * y + K(1, 2));

    return {u, v};
}

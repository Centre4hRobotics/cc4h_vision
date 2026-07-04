#include "cc4h_vision/apriltag/multitag.hpp"

#include <array>
#include <opencv2/calib3d.hpp>
#include <opencv2/core/eigen.hpp>
#include <opencv2/core/matx.hpp>
#include <optional>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/camera.hpp"
#include "cc4h_vision/math/coordinate_system.hpp"
#include "cc4h_vision/math/coordinate_transform.hpp"

cc4h_vision::MultiTagPoseEstimator::MultiTagPoseEstimator(
    const cc4h_vision::Camera& camera) noexcept
    : valid_vecs(false), camera(camera) {}

std::optional<Eigen::Isometry3d> cc4h_vision::MultiTagPoseEstimator::operator()(
    const std::vector<cc4h_vision::AprilTag>& tags) noexcept {
    if (tags.size() < 1) {
        return std::nullopt;
    }

    // Get screen corners
    std::vector<cv::Point2d> image_points;
    image_points.reserve(tags.size() * 4);

    // Get world corners
    std::vector<cv::Point3d> world_points;
    world_points.reserve(tags.size() * 4);

    for (const cc4h_vision::AprilTag& tag : tags) {
        static const double half_tag = 0.1651 / 2;
        static const std::array<Eigen::Vector3d, 4> corner_positions = {
            Eigen::Vector3d{-half_tag, -half_tag, 0.0},
            Eigen::Vector3d{half_tag, -half_tag, 0.0},
            Eigen::Vector3d{half_tag, half_tag, 0.0},
            Eigen::Vector3d{-half_tag, half_tag, 0.0}};
        static const cc4h_vision::CoordinateTransform transform =
            cc4h_vision::CoordinateTransform::between(
                cc4h_vision::CoordinateSystem::NWU,
                cc4h_vision::CoordinateSystem::EDN);
        for (int i = 0; i < 4; i++) {
            image_points.emplace_back(tag.corners[i].x(), tag.corners[i].y());
            Eigen::Vector3d world_point =
                transform.apply(tag.global_pose * corner_positions[i]);
            world_points.emplace_back(world_point.x(), world_point.y(),
                                      world_point.z());
        }
    }

    cv::Vec3d new_rvec = rvec, new_tvec = tvec;
    cv::solvePnP(world_points, image_points, camera.get_calibration().intrinsic,
                 camera.get_calibration().distortion, new_rvec, new_tvec, true);
    cv::Matx33d new_rotation;
    cv::Rodrigues(new_rvec, new_rotation);

    Eigen::Vector3d t;
    Eigen::Matrix3d R;

    cv::cv2eigen(new_rotation, R);
    cv::cv2eigen(new_tvec, t);

    Eigen::Isometry3d new_pose = Eigen::Isometry3d::Identity();
    new_pose.linear() = R;
    new_pose.translation() = t;

    static const cc4h_vision::CoordinateTransform transform =
        cc4h_vision::CoordinateTransform::between(
            cc4h_vision::CoordinateSystem::EDN,
            cc4h_vision::CoordinateSystem::NWU);
    // validate new pose
    if (tags.size() >= 2) {
        rvec = new_rvec;
        tvec = new_tvec;
        valid_vecs = true;
        return transform.apply(new_pose);
    } else if (valid_vecs) {
        cv::Matx33d old_rotation;
        cv::Rodrigues(rvec, old_rotation);

        Eigen::Matrix3d old_R;
        cv::cv2eigen(old_rotation, old_R);

        Eigen::Vector3d old_t;
        cv::cv2eigen(tvec, old_t);

        Eigen::Isometry3d old_pose = Eigen::Isometry3d::Identity();
        old_pose.linear() = old_R;
        old_pose.translation() = old_t;

        if ((old_pose.translation() - new_pose.translation()).squaredNorm() <=
            0.5 * 0.5) {
            rvec = new_rvec;
            tvec = new_tvec;
            valid_vecs = true;
            return transform.apply(new_pose);
        }
    }

    return std::nullopt;
}

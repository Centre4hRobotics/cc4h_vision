#include "cc4h_vision/apriltag/multitag.hpp"

#include <array>
#include <expected>
#include <opencv2/calib3d.hpp>
#include <opencv2/core.hpp>
#include <opencv2/core/eigen.hpp>
#include <opencv2/core/matx.hpp>
#include <optional>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/camera.hpp"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/exceptions.hpp"
#include "cc4h_vision/math/coordinate_system.hpp"
#include "cc4h_vision/math/coordinate_transform.hpp"

cc4h_vision::MultiTagPoseEstimator::MultiTagPoseEstimator(
    const cc4h_vision::Camera& camera) noexcept
    : old_pose(std::nullopt),
      camera_calibration(camera.get_calibration()),
      camera_pose(camera.get_pose()) {}

auto cc4h_vision::MultiTagPoseEstimator::operator()(
    const std::vector<cc4h_vision::AprilTag>& tags) noexcept
    -> std::expected<Eigen::Isometry3d, cc4h_vision::PoseEstimationException> {
    if (tags.size() < 2) {
        return std::unexpected{
            cc4h_vision::PoseEstimationException::NOT_ENOUGH_TAGS};
    }

    // Get screen corners
    std::vector<cv::Point2d> image_points;
    image_points.reserve(tags.size() * 4);

    // Get world corners
    std::vector<cv::Point3d> world_points;
    world_points.reserve(tags.size() * 4);

    for (const cc4h_vision::AprilTag& tag : tags) {
        if (!tag.global_pose.has_value()) {
            continue;
        }
        static const double half_tag = 0.1651 / 2;

        const std::array<Eigen::Vector3d, 4> corner_positions = {
            *tag.global_pose * Eigen::Vector3d{0.0, -half_tag, -half_tag},
            *tag.global_pose * Eigen::Vector3d{0.0, +half_tag, -half_tag},
            *tag.global_pose * Eigen::Vector3d{0.0, +half_tag, +half_tag},
            *tag.global_pose * Eigen::Vector3d{0.0, -half_tag, +half_tag}};

        const cc4h_vision::CoordinateTransform nwu_to_edn =
            cc4h_vision::CoordinateTransform::between(
                cc4h_vision::CoordinateSystem::NWU,
                cc4h_vision::CoordinateSystem::EDN);

        for (int i = 0; i < 4; i++) {
            image_points.emplace_back(tag.corners.at(i).x(),
                                      tag.corners.at(i).y());
            Eigen::Vector3d edn_world_point =
                nwu_to_edn.apply(corner_positions.at(i));
            world_points.emplace_back(edn_world_point.x(), edn_world_point.y(),
                                      edn_world_point.z());
        }
    }

    if (image_points.size() < 8) {
        return std::unexpected{
            cc4h_vision::PoseEstimationException::NOT_ENOUGH_TAGS};
    }

    cv::Vec3d rvec;
    cv::Vec3d tvec;

    try {
        bool ret = cv::solvePnP(world_points, image_points,
                                camera_calibration.intrinsic,
                                camera_calibration.distortion, rvec, tvec,
                                false, cv::SOLVEPNP_EPNP);

        if (!ret) {
            return std::unexpected(
                cc4h_vision::PoseEstimationException::SOLVEPNP_FAILED);
        }

        ret = cv::solvePnP(world_points, image_points,
                           camera_calibration.intrinsic,
                           camera_calibration.distortion, rvec, tvec, true,
                           cv::SOLVEPNP_ITERATIVE);

        if (!ret) {
            return std::unexpected(
                cc4h_vision::PoseEstimationException::SOLVEPNP_FAILED);
        }
    } catch (const cv::Exception& e) {
        return std::unexpected(
            cc4h_vision::PoseEstimationException::SOLVEPNP_CRASH);
    }

    cv::Matx33d new_rotation;
    cv::Rodrigues(rvec, new_rotation);

    Eigen::Vector3d translation;
    Eigen::Matrix3d rotation;

    cv::cv2eigen(new_rotation, rotation);
    cv::cv2eigen(tvec, translation);

    Eigen::Isometry3d pose = Eigen::Isometry3d::Identity();
    pose.linear() = rotation.transpose();
    pose.translation() = -rotation.transpose() * translation;

    static const cc4h_vision::CoordinateTransform edn_to_nwu =
        cc4h_vision::CoordinateTransform::between(
            cc4h_vision::CoordinateSystem::EDN,
            cc4h_vision::CoordinateSystem::NWU);

    pose = edn_to_nwu.apply(pose);

    // validate new pose
    /*
    if (old_pose.has_value() && tags.size() < 2) {
        if ((old_pose->translation() - pose.translation()).squaredNorm() >=
            0.5 * 0.5) {
            return std::unexpected{
                cc4h_vision::MultiTagException::JUMP_TOO_LARGE};
        }
    }
    */

    old_pose = pose;
    return pose;
}

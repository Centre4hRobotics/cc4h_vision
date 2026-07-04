#include <optional>
#include <string>
#include <vector>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "catch2/catch_approx.hpp"
#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/apriltag/multitag.hpp"
#include "cc4h_vision/camera/camera.hpp"
#include "test.hpp"

TEST_CASE("Test Single-Tag Multi-Tag Pose Estimation", "[apriltag][opencv]") {
    // clang-format off
    auto params = GENERATE(
        std::tuple{Eigen::Translation3d{2, 0, 0} * Eigen::Quaterniond::Identity()},
        std::tuple{Eigen::Translation3d{2, 1, 0} * Eigen::Quaterniond::Identity()},
        std::tuple{Eigen::Translation3d{2, 1, 1} * Eigen::Quaterniond::Identity()},
        std::tuple{Eigen::Translation3d{1, 0, 0} * Eigen::Quaterniond::Identity()}
    );
    // clang-format on

    auto [tag_pose] = params;

    cc4h_vision::Camera camera =
        cc4h_vision::testing::mock_camera(Eigen::Isometry3d::Identity());
    cc4h_vision::AprilTag tag =
        cc4h_vision::testing::mock_tag(tag_pose, camera, 1);

    cc4h_vision::MultiTagPoseEstimator estimator{camera};

    std::vector<cc4h_vision::AprilTag> tags = {tag};

    std::optional<Eigen::Isometry3d> pose_opt = estimator(tags);

    REQUIRE(pose_opt.has_value());

    Eigen::Isometry3d pose = pose_opt.value();

    double translation_norm = pose.translation().norm();
    double rotation_trace = pose.linear().trace();

    REQUIRE(translation_norm == Catch::Approx(0.0));
    REQUIRE(rotation_trace == Catch::Approx(3.0));
}

TEST_CASE("Test Multi-Tag Pose Estimation", "[apriltag][opencv]") {
    // clang-format off
    auto params = GENERATE(
        std::vector<Eigen::Isometry3d>{Eigen::Translation3d{2, 0, 0} * Eigen::Quaterniond::Identity(), Eigen::Translation3d{2, 1, 0} * Eigen::Quaterniond::Identity(), Eigen::Translation3d{2, 1, 1} * Eigen::Quaterniond::Identity()}
    );
    // clang-format on

    cc4h_vision::Camera cam =
        cc4h_vision::testing::mock_camera(Eigen::Isometry3d::Identity());

    std::vector<cc4h_vision::AprilTag> tags;
    tags.reserve(params.size());

    for (int i = 0; i < params.size(); i++) {
        tags.push_back(cc4h_vision::testing::mock_tag(params[i], cam, i + 1));
    }

    cc4h_vision::MultiTagPoseEstimator estimator{cam};

    std::optional<Eigen::Isometry3d> pose_opt = estimator(tags);

    REQUIRE(pose_opt.has_value());

    Eigen::Isometry3d pose = pose_opt.value();

    double translation_norm = pose.translation().norm();
    double d_rotation = pose.linear().trace();
    INFO(pose.translation());
    REQUIRE(translation_norm == Catch::Approx(0.0));
    REQUIRE(d_rotation == Catch::Approx(3.0));
}

TEST_CASE("Test Rejection of Jumps", "[apriltag][opencv]") {}

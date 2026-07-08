#include <expected>
#include <vector>

#include "Eigen/Geometry"
#include "catch2/catch_approx.hpp"
#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/apriltag/multitag.hpp"
#include "cc4h_vision/camera/camera.hpp"
#include "test.hpp"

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

    cc4h_vision::MultiTagPoseEstimator estimator{cam.get_calibration()};

    auto pose_opt = estimator(tags);

    REQUIRE(pose_opt.has_value());

    Eigen::Isometry3d pose = pose_opt.value();

    REQUIRE(pose.isApprox(cam.get_pose(), cc4h_vision::testing::epsilon));
}

#include <cstdlib>

#include "Eigen/Geometry"
#include "catch2/catch_message.hpp"
#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/camera.hpp"
#include "test.hpp"

TEST_CASE("Test Single Tag", "[apriltag]") {
    // clang-format off
    auto params = GENERATE(
        Eigen::Translation3d{2, 0, 0} * Eigen::Quaterniond::Identity(),
        Eigen::Translation3d{1, 0, 0} * Eigen::Quaterniond::Identity(),
        Eigen::Translation3d{2, 1, 0} * Eigen::Quaterniond::Identity(),
        Eigen::Translation3d{2, 1, 1} * Eigen::Quaterniond::Identity()
    );
    // clang-format on

    Eigen::Isometry3d tag_pose = params;

    cc4h_vision::Camera cam =
        cc4h_vision::testing::mock_camera(Eigen::Isometry3d::Identity());
    cc4h_vision::AprilTag tag =
        cc4h_vision::testing::mock_tag(tag_pose, cam, 1);

    for (auto& corner : tag.corners) {
        UNSCOPED_INFO("Corner: " << corner);
    }

    auto tag_derived_pose = tag.calculate_camera_to_tag(cam.get_calibration());

    if (!tag_derived_pose.has_value()) {
        UNSCOPED_INFO("Tag pose calculation failed with message: \""
                      << tag_derived_pose.error() << '\"');
        FAIL();
    }

    INFO("Tag Translation" << tag_derived_pose->translation());

    REQUIRE(
        tag_derived_pose->isApprox(tag_pose, cc4h_vision::testing::epsilon));
}

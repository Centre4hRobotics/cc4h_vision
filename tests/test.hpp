#ifndef TEST_HPP
#define TEST_HPP

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/camera/camera.hpp"
#include "cc4h_vision/vision.hpp"

namespace cc4h_vision::testing {

Eigen::Vector2d world_to_cam_point(const Eigen::Vector3d& point,
                                   const cc4h_vision::Camera& camera);

cc4h_vision::Camera mock_camera(const Eigen::Isometry3d& pose);

cc4h_vision::AprilTag mock_tag(const Eigen::Isometry3d& tag_pose,
                               const cc4h_vision::Camera& camera,
                               unsigned int tag_id = 1);

constexpr double epsilon = 1e-8;

}  // namespace cc4h_vision::testing

#endif  // TEST_HPP

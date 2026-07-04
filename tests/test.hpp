#ifndef TEST_HPP
#define TEST_HPP

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "cc4h_vision/camera/camera.hpp"
#include "cc4h_vision/vision.hpp"

namespace cc4h_vision::testing {

Eigen::Vector2d world_to_cam_point(Eigen::Vector3d point,
                                   const cc4h_vision::Camera& camera);

cc4h_vision::Camera mock_camera(Eigen::Isometry3d pose);

cc4h_vision::AprilTag mock_tag(Eigen::Isometry3d tag_pose,
                               const cc4h_vision::Camera& camera,
                               unsigned int tag_id);

Eigen::Isometry3d make_isometry(double tx, double ty, double tz, double qw,
                                double qx, double qy, double qz) noexcept;

}  // namespace cc4h_vision::testing

#endif  // TEST_HPP

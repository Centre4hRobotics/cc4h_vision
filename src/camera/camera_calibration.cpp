#include "cc4h_vision/camera/camera_calibration.hpp"

#include <opencv2/core/hal/interface.h>

#include <opencv2/core/matx.hpp>
#include <vector>

#include "nlohmann/json.hpp"

cc4h_vision::CameraCalibration::CameraCalibration() noexcept
    : rotation(0),
      intrinsic(cv::Matx33d::eye()),
      distortion(cv::Mat::zeros(1, 5, CV_64F)) {}

cc4h_vision::CameraCalibration::CameraCalibration(
    const nlohmann::json& camera_profile) noexcept {
    resolution = {
        .width = camera_profile.value("/resolution/x"_json_pointer, 640),
        .height = camera_profile.value("/resolution/y"_json_pointer, 480)};

    rotation = camera_profile.value("rotation", 0);

    // A 3, 5, 8, or 14 element array
    std::vector<double> distortion_data =
        camera_profile.value("distortion", std::vector<double>{0, 0, 0, 0, 0});
    distortion = cv::Mat{1, static_cast<int>(distortion_data.size()), CV_64F,
                         distortion_data.data()};

    /**
        Fx s  Cx
        0  Fy Cy
        0  0  1
    */
    // skew (s) is assumed to be zero, as it is on all modern sensors.
    intrinsic =
        cv::Matx33d{camera_profile.value("/intrinsics/Fx"_json_pointer, 1.0),
                    0,
                    camera_profile.value("/intrinsics/Cx"_json_pointer, 0.0),
                    0,
                    camera_profile.value("/intrinsics/Fy"_json_pointer, 1.0),
                    camera_profile.value("/intrinsics/Cy"_json_pointer, 0.0),
                    0,
                    0,
                    1};
}

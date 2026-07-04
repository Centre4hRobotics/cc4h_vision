#include "cc4h_vision/camera/camera_calibration.hpp"

#include <vector>

#include "nlohmann/json.hpp"

cc4h_vision::CameraCalibration::CameraCalibration() noexcept {
    resolution = {640, 480};
    rotation = 0;
    distortion = cv::Mat{0, 0, 0, 0, 0};
    intrinsic = cv::Matx33d::eye();
}

cc4h_vision::CameraCalibration::CameraCalibration(
    const nlohmann::json& camera_profile) noexcept {
    resolution = {camera_profile["resolution"]["x"].get<int>(),
                  camera_profile["resolution"]["y"].get<int>()};

    rotation = camera_profile["rotation"];

    // A 3, 5, 8, or 14 element array
    std::vector<double> distortion_data = camera_profile["distortion"];
    distortion = cv::Mat{1, static_cast<int>(distortion_data.size()), CV_64F,
                         distortion_data.data()};

    /**
        Fx 0  Cx
        0  Fy Cy
        0  0  1
    */
    intrinsic = {camera_profile["intrinsics"]["Fx"],
                 0,
                 camera_profile["intrinsics"]["Cx"],
                 0,
                 camera_profile["intrinsics"]["Fy"],
                 camera_profile["intrinsics"]["Cy"],
                 0,
                 0,
                 1};
}

#include "cc4h_vision/camera/camera.hpp"

#include <Eigen/Geometry>
#include <nlohmann/json.hpp>
#include <variant>

cc4h_vision::Camera::Camera(cc4h_vision::CameraCalibration calibration,
                            unsigned int rotation, int index,
                            const nlohmann::json& capture_settings,
                            Eigen::Isometry3d pose) noexcept
    : calibration(std::move(calibration)),
      rotate_dist(rotation),
      capture(std::move(get_capture(capture_settings))),
      raw_frame(Frame{color, calibration.resolution}),
      gray_frame(Frame{false, calibration.resolution}),
      color(std::visit([](const auto& capture) { return capture.color(); },
                       capture)),
      pose(std::move(pose)),
      index(index) {}

void cc4h_vision::Camera::update() noexcept {
    std::visit([this](auto& capture) { capture.get_frame(raw_frame); },
               capture);
    if (!raw_frame.data.empty()) {
        cv::cvtColor(raw_frame.data, gray_frame.data, cv::COLOR_RGB2GRAY);
    }
}

cc4h_vision::Frame& cc4h_vision::Camera::get_raw_frame() noexcept {
    return raw_frame;
}

cc4h_vision::Frame& cc4h_vision::Camera::get_gray_frame() noexcept {
    return gray_frame;
}
const cc4h_vision::Frame& cc4h_vision::Camera::get_raw_frame() const noexcept {
    return raw_frame;
}
const cc4h_vision::Frame& cc4h_vision::Camera::get_gray_frame() const noexcept {
    return gray_frame;
}
void cc4h_vision::Camera::rotate_frame() noexcept {
    switch (rotate_dist) {
        case 0:
            break;
        case 90:
            cv::rotate(raw_frame.data, raw_frame.data,
                       cv::ROTATE_90_COUNTERCLOCKWISE);
            cv::rotate(gray_frame.data, gray_frame.data,
                       cv::ROTATE_90_COUNTERCLOCKWISE);
            break;
        case 180:
            cv::rotate(raw_frame.data, raw_frame.data, cv::ROTATE_180);
            cv::rotate(gray_frame.data, gray_frame.data, cv::ROTATE_180);
            break;
        case 270:
            cv::rotate(raw_frame.data, raw_frame.data, cv::ROTATE_90_CLOCKWISE);
            cv::rotate(gray_frame.data, gray_frame.data,
                       cv::ROTATE_90_CLOCKWISE);
            break;
    }
}
const cc4h_vision::CameraCalibration& cc4h_vision::Camera::get_calibration()
    const noexcept {
    return calibration;
}

const Eigen::Isometry3d& cc4h_vision::Camera::get_pose() const noexcept {
    return pose;
}

int cc4h_vision::Camera::get_index() const noexcept { return index; }

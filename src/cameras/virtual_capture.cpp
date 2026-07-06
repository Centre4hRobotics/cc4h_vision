#include "cc4h_vision/cameras/virtual_capture.hpp"

#include <opencv2/core/mat.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <string>

#include "nlohmann/json.hpp"

std::string cc4h_vision::VirtualCapture::file{""};

cc4h_vision::VirtualCapture::VirtualCapture(
    const nlohmann::json& capture_settings) {
    in_color = capture_settings["color"].get<bool>();
    resolution = {capture_settings["resolution"]["x"].get<int>(),
                  capture_settings["resolution"]["y"].get<int>()};
}

bool cc4h_vision::VirtualCapture::color() const noexcept { return in_color; }

void cc4h_vision::VirtualCapture ::get_frame(
    cc4h_vision::Frame& target) noexcept {
    cv::Mat image;
    if (in_color) {
        image = cv::imread(file, cv::IMREAD_COLOR);
    } else {
        image = cv::imread(file, cv::IMREAD_GRAYSCALE);
    }

    cv::resize(image, target.data, {resolution.width, resolution.height});
}

#include "captures/virtual_capture.hpp"

#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <opencv2/imgproc.hpp>

#include "cc4h_vision/camera/frame.hpp"

cc4h_vision::VirtualCapture::VirtualCapture(
    const nlohmann::json& capture_settings) noexcept
    : in_color(capture_settings.value("color", false)),
      resolution(
          {.width = capture_settings.value("/resolution/x"_json_pointer, 0),
           .height = capture_settings.value("/resolution/y"_json_pointer, 0)}),
      frame(resolution, in_color ? 3U : 1U) {}

cc4h_vision::Frame cc4h_vision::VirtualCapture::get_frame() {
    cv::Mat image;
    if (in_color) {
        image = cv::imread(file, cv::IMREAD_COLOR);
    } else {
        image = cv::imread(file, cv::IMREAD_GRAYSCALE);
    }

    cv::resize(image, image, {resolution.width, resolution.height});

    if (!in_color) {
        cv::cvtColor(image, image, cv::COLOR_BGR2GRAY);
    }

    if (frame.data.size() < image.total() * image.elemSize()) {
        frame = cc4h_vision::Frame{resolution, image.channels(), image.step};
    }

    std::memcpy(frame.data.data(), image.data,
                image.total() * image.elemSize());

    return frame;
}

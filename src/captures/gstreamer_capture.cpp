#include "captures/gstreamer_capture.hpp"

#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

#include "cc4h_vision/camera/frame.hpp"

cc4h_vision::GStreamerCapture::GStreamerCapture(
    const nlohmann::json& capture_settings)
    : in_color(capture_settings.value("/color"_json_pointer, false)),
      frame{resolution, in_color ? 3 : 1} {
    std::string cap_str = std::format(
        "{} {} ! video/x-raw, width={}, height={} ! videoconvert ! "
        "video/x-raw, format=BGR ! appsink drop=true",
        capture_settings["backend"].get<std::string_view>(),
        capture_settings["device"].get<std::string_view>(),
        capture_settings["resolution"]["x"].get<int>(),
        capture_settings["resolution"]["y"].get<int>());

    capture = cv::VideoCapture{cap_str, cv::CAP_GSTREAMER};

    if (!capture.isOpened()) {
        throw std::runtime_error("Failed to open camera!");
    }
}
cc4h_vision::GStreamerCapture::~GStreamerCapture() noexcept {
    capture.release();
}
cc4h_vision::Frame cc4h_vision::GStreamerCapture::get_frame() {
    cv::Mat image;
    bool grabbed_frame = capture.read(image);
    if (!grabbed_frame || image.empty()) {
        return frame;
    }

    if (!in_color) {
        cv::cvtColor(image, image, cv::COLOR_BGR2GRAY);
    }

    if (!image.isContinuous()) {
        image = image.clone();
    }

    if (frame.data.size() < image.total() * image.elemSize()) {
        frame = cc4h_vision::Frame{resolution, image.channels(), image.step};
    }

    std::memcpy(frame.data.data(), image.data,
                image.total() * image.elemSize());

    return frame;
}

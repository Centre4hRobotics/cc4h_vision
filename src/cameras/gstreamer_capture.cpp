#include "cc4h_vision/cameras/gstreamer_capture.hpp"

#include <format>
#include <string_view>

#include "nlohmann/json.hpp"
#include "opencv2/videoio.hpp"

cc4h_vision::GStreamerCapture::GStreamerCapture(
    const nlohmann::json& capture_settings) noexcept {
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

    capture.set(cv::CAP_PROP_FRAME_WIDTH,
                capture_settings["resolution"]["x"].get<int>());
    in_color = capture_settings["color"].get<bool>();
}
cc4h_vision::GStreamerCapture::~GStreamerCapture() noexcept {
    capture.release();
}
bool cc4h_vision::GStreamerCapture::color() const noexcept { return in_color; }
void cc4h_vision::GStreamerCapture::get_frame(
    cc4h_vision::Frame& target) noexcept {
    bool ok = capture.read(target.data);

    if (!ok || target.data.empty()) {
        return;
    }
}

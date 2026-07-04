#include "cc4h_vision/cameras/opencv_capture.hpp"

#include "nlohmann/json.hpp"
#include "opencv2/videoio.hpp"

cc4h_vision::OpenCVCapture::OpenCVCapture(
    const nlohmann::json& capture_settings) {
    capture = cv::VideoCapture{capture_settings["camera_index"].get<int>()};

    if (!capture.isOpened()) {
        throw std::runtime_error("Failed to open camera!");
    }

    capture.set(cv::CAP_PROP_FRAME_WIDTH,
                capture_settings["resolution"]["x"].get<int>());
    capture.set(cv::CAP_PROP_FRAME_HEIGHT,
                capture_settings["resolution"]["y"].get<int>());
    in_color = capture_settings["color"].get<bool>();
}
cc4h_vision::OpenCVCapture::~OpenCVCapture() noexcept { capture.release(); }
bool cc4h_vision::OpenCVCapture::color() const noexcept { return in_color; }
void cc4h_vision::OpenCVCapture::get_frame(
    cc4h_vision::Frame& target) noexcept {
    bool ok = capture.read(target.data);

    if (!ok || target.data.empty()) {
        return;
    }
}

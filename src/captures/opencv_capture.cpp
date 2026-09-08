#include "captures/opencv_capture.hpp"

#include <nlohmann/json.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

#include "cc4h_vision/camera/frame.hpp"

cc4h_vision::OpenCVCapture::OpenCVCapture(
    const nlohmann::json& capture_settings)
    : capture(cv::VideoCapture{
          capture_settings.value("/camera_index"_json_pointer, 0)}),
      resolution{
          .width = capture_settings.value("/resolution/x"_json_pointer, 0),
          .height = capture_settings.value("/resolution/y"_json_pointer, 0)},
      in_color(capture_settings.value("/color"_json_pointer, false)),
      frame{resolution, in_color ? 3 : 1} {
    if (!capture.isOpened()) {
        throw std::runtime_error("Failed to open camera!");
    }

    capture.set(cv::CAP_PROP_FRAME_WIDTH, resolution.width);
    capture.set(cv::CAP_PROP_FRAME_HEIGHT, resolution.height);
}

cc4h_vision::OpenCVCapture::~OpenCVCapture() noexcept { capture.release(); }

cc4h_vision::Frame cc4h_vision::OpenCVCapture::get_frame() {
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

#ifndef CC4H_OPENCV_CAPTURE_HPP
#define CC4H_OPENCV_CAPTURE_HPP

#include <nlohmann/json.hpp>
#include <opencv2/videoio.hpp>

#include "cc4h_vision/camera/capture.hpp"
#include "cc4h_vision/camera/frame.hpp"

namespace cc4h_vision {

class OpenCVCapture : public Capture {
private:
    cv::VideoCapture capture;
    Resolution resolution;
    bool in_color;
    Frame frame;

public:
    explicit OpenCVCapture(const nlohmann::json& capture_settings);

    OpenCVCapture(const OpenCVCapture&) noexcept = delete;
    OpenCVCapture& operator=(const OpenCVCapture&) noexcept = delete;

    OpenCVCapture(OpenCVCapture&&) noexcept = default;
    OpenCVCapture& operator=(OpenCVCapture&&) noexcept = default;

    ~OpenCVCapture() noexcept override;

    [[nodiscard]] Frame get_frame() override;
};

}  // namespace cc4h_vision

#endif  // CC4H_OPENCV_CAPTURE_HPP

#ifndef CC4H_GSTREAMER_CAPTURE_HPP
#define CC4H_GSTREAMER_CAPTURE_HPP

#include <nlohmann/json.hpp>
#include <opencv2/videoio.hpp>

#include "cc4h_vision/camera/capture.hpp"
#include "cc4h_vision/camera/frame.hpp"

namespace cc4h_vision {

class GStreamerCapture : public Capture {
private:
    cv::VideoCapture capture;
    bool in_color;
    Resolution resolution;
    Frame frame;

public:
    explicit GStreamerCapture(const nlohmann::json& capture_settings);
    GStreamerCapture(const GStreamerCapture&) = delete;
    GStreamerCapture& operator=(const GStreamerCapture&) = delete;
    GStreamerCapture(GStreamerCapture&&) = default;
    GStreamerCapture& operator=(GStreamerCapture&&) = default;
    ~GStreamerCapture() noexcept override;

    [[nodiscard]] Frame get_frame() override;
};

}  // namespace cc4h_vision

#endif  // CC4H_GSTREAMER_CAPTURE_HPP

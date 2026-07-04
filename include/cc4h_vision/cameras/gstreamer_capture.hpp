#ifndef GSTREAMER_CAPTURE_HPP
#define GSTREAMER_CAPTURE_HPP

#include <opencv2/videoio.hpp>

#include "cc4h_vision/camera/capture_base.hpp"
#include "nlohmann/json.hpp"

namespace cc4h_vision {

class GStreamerCapture : public CaptureBase {
private:
    bool in_color;
    cv::VideoCapture capture;

public:
    GStreamerCapture(const nlohmann::json& capture_settings);
    ~GStreamerCapture() noexcept override;
    bool color() const noexcept override;
    void get_frame(Frame& target) noexcept override;
};

}  // namespace cc4h_vision

#endif  // GSTREAMER_CAPTURE_HPP

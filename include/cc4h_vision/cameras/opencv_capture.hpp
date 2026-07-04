#ifndef CV2_CAPTURE_HPP
#define CV2_CAPTURE_HPP

#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

#include "cc4h_vision/camera/capture_base.hpp"
#include "cc4h_vision/camera/frame.hpp"
#include "nlohmann/json.hpp"

namespace cc4h_vision {

class OpenCVCapture : public CaptureBase {
private:
    bool in_color;
    cv::VideoCapture capture;

public:
    OpenCVCapture(const nlohmann::json& capture_settings);
    ~OpenCVCapture() noexcept override;
    bool color() const noexcept override;
    void get_frame(Frame& target) noexcept override;
};

}  // namespace cc4h_vision

#endif  // CV2_CAPTURE_HPP

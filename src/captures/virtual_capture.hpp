#ifndef CC4H_VIRTUAL_CAPTURE_HPP
#define CC4H_VIRTUAL_CAPTURE_HPP

#include <nlohmann/json.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <string>

#include "cc4h_vision/camera/capture.hpp"
#include "cc4h_vision/camera/frame.hpp"

namespace cc4h_vision {

class VirtualCapture : public Capture {
private:
    bool in_color;
    Resolution resolution;
    Frame frame;

public:
    inline static std::string file{};

    explicit VirtualCapture(const nlohmann::json& capture_settings) noexcept;

    VirtualCapture(const VirtualCapture&) noexcept = delete;
    VirtualCapture& operator=(const VirtualCapture&) noexcept = delete;

    VirtualCapture(VirtualCapture&&) noexcept = default;
    VirtualCapture& operator=(VirtualCapture&&) noexcept = default;

    ~VirtualCapture() noexcept override = default;

    [[nodiscard]] Frame get_frame() override;
};

}  // namespace cc4h_vision

#endif  // CC4H_VIRTUAL_CAPTURE_HPP

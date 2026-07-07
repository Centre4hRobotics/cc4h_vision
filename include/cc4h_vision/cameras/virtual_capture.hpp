#ifndef VIRTUAL_CAPTURE_HPP
#define VIRTUAL_CAPTURE_HPP

#include <string>

#include "cc4h_vision/camera/capture_base.hpp"
#include "cc4h_vision/camera/frame.hpp"
#include "nlohmann/json.hpp"

namespace cc4h_vision {

class VirtualCapture : public CaptureBase {
private:
    bool in_color;
    Resolution resolution;

public:
    static std::string file;

    explicit VirtualCapture(const nlohmann::json& capture_settings);
    VirtualCapture(const VirtualCapture&) noexcept = delete;
    VirtualCapture& operator=(const VirtualCapture&) noexcept = delete;
    VirtualCapture(VirtualCapture&&) noexcept = default;
    VirtualCapture& operator=(VirtualCapture&&) noexcept = default;

    ~VirtualCapture() noexcept override = default;

    [[nodiscard]]
    bool color() const noexcept override;
    void get_frame(Frame& target) noexcept override;
};

}  // namespace cc4h_vision

#endif  // VIRTUAL_CAPTURE_HPP

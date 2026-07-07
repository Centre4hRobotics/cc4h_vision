#ifndef VARIANTS_HPP
#define VARIANTS_HPP

#include "cc4h_vision/cameras/gstreamer_capture.hpp"
#include "cc4h_vision/cameras/opencv_capture.hpp"
#include "cc4h_vision/cameras/virtual_capture.hpp"
#include "nlohmann/json.hpp"

namespace cc4h_vision {

using CaptureVariant =
    std::variant<OpenCVCapture, GStreamerCapture, VirtualCapture>;

[[nodiscard]]
CaptureVariant get_capture(const nlohmann::json& json) noexcept;

}  // namespace cc4h_vision

#endif  // VARIANTS_HPP

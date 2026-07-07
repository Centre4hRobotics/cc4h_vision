#include "cc4h_vision/cameras/variants.hpp"

#include <cc4h_vision/cameras/gstreamer_capture.hpp>
#include <cc4h_vision/cameras/opencv_capture.hpp>
#include <functional>
#include <string_view>

#include "cc4h_vision/cameras/virtual_capture.hpp"
#include "nlohmann/json.hpp"

using ConstructorFn =
    std::function<cc4h_vision::CaptureVariant(const nlohmann::json&)>;
template <typename T>
ConstructorFn gen_func() noexcept {
    return [](const nlohmann::json& j) { return T{j}; };
}

cc4h_vision::CaptureVariant cc4h_vision::get_capture(
    const nlohmann::json& json) noexcept {
    // clang-format off
    static const std::map<std::string_view, ConstructorFn> map = {
        {"opencv", gen_func<OpenCVCapture>()},
        {"gstreamer", gen_func<GStreamerCapture>()},
        {"virtual", gen_func<VirtualCapture>()}
    };
    // clang-format on
    return map.at(json["type"].get<std::string_view>())(json);
}

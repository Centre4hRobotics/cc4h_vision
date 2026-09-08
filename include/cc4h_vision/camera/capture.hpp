#ifndef CC4H_CAPTURE_HPP
#define CC4H_CAPTURE_HPP

#include <memory>
#include <nlohmann/json.hpp>

#include "cc4h_vision/camera/frame.hpp"

namespace cc4h_vision {

class Capture;

/**
 * @brief Creates a capture given the capture's settings.
 * @param settings Capture settings in JSON
 * @returns The new capture.
 */
std::unique_ptr<Capture> create_capture(const nlohmann::json& settings);

class Capture {
public:
    Capture() noexcept = default;

    Capture(const Capture&) noexcept = default;
    Capture& operator=(const Capture&) noexcept = default;

    Capture(Capture&&) noexcept = default;
    Capture& operator=(Capture&&) noexcept = default;

    virtual ~Capture() noexcept = default;

    /**
     * @brief Gets a frame from the capture.
     * @return The new frame.
     */
    [[nodiscard]]
    virtual Frame get_frame() = 0;
};

}  // namespace cc4h_vision

#endif  // CC4H_CAPTURE_HPP

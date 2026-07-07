#ifndef CAPTURE_BASE_HPP
#define CAPTURE_BASE_HPP

#include "cc4h_vision/camera/frame.hpp"

namespace cc4h_vision {

class CaptureBase {
public:
    CaptureBase() noexcept = default;
    CaptureBase(const CaptureBase&) noexcept = default;
    CaptureBase& operator=(const CaptureBase&) noexcept = default;
    CaptureBase(CaptureBase&&) noexcept = default;
    CaptureBase& operator=(CaptureBase&&) noexcept = default;
    virtual ~CaptureBase() noexcept = default;
    /**
     * @brief Checks whether this capture is in color.
     * @returns `true` if it is in color, `false` if not.
     */
    [[nodiscard]]
    virtual bool color() const noexcept = 0;
    /**
     * Gets a frame from the capture.
     * @param target The frame to write into. Overwrites any data already there.
     */
    virtual void get_frame(Frame& target) noexcept = 0;
};

}  // namespace cc4h_vision

#endif  // CAPTURE_BASE_HPP

#ifndef CAMERA_UTIL_HPP
#define CAMERA_UTIL_HPP

#include <opencv2/core/mat.hpp>

#include "cc4h_vision/camera/resolution.hpp"

namespace cc4h_vision {

/**
 * A thin wrapper around cv::Mat for representing an image frame.
 */
struct Frame {
    cv::Mat data;
    Frame(bool color, Resolution resolution) noexcept;
};

}  // namespace cc4h_vision

#endif  // CAMERA_UTIL_HPP

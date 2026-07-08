#ifndef CAMERA_UTIL_HPP
#define CAMERA_UTIL_HPP

#include <Eigen/Core>
#include <opencv2/core/mat.hpp>

namespace cc4h_vision {

struct Resolution {
    int width = 0;
    int height = 0;

    [[nodiscard]]
    Eigen::Vector2d to_vector() const noexcept {
        return {width, height};
    }
};

/**
 * A thin wrapper around cv::Mat for representing an image frame.
 */
struct Frame {
    cv::Mat data;
    Resolution resolution;
    Frame(bool color, Resolution resolution) noexcept;
};

}  // namespace cc4h_vision

#endif  // CAMERA_UTIL_HPP

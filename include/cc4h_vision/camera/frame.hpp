#ifndef CAMERA_UTIL_HPP
#define CAMERA_UTIL_HPP

#include <Eigen/Core>
#include <cstddef>

namespace cc4h_vision {

/**
 * @brief Represents an image resolution.
 * 
 */
struct Resolution {
    int width = 0;
    int height = 0;

    [[nodiscard]]
    Eigen::Vector2d to_vector() const noexcept {
        return {width, height};
    }
};

/**
 * @brief Represents an image.
 */
struct Frame {
    Resolution resolution;

    unsigned int channels;  /// 1 = grayscale, 3 = RGB/BGR
    std::size_t stride;     /// Bytes per row
    std::vector<std::uint8_t> data;

    Frame(Resolution resolution, int channels = 1,
          std::size_t stride_in = 0) noexcept;
};

}  // namespace cc4h_vision

#endif  // CAMERA_UTIL_HPP

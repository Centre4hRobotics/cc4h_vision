#ifndef RESOLUTION_HPP
#define RESOLUTION_HPP

#include "Eigen/Core"
namespace cc4h_vision {

struct Resolution {
    int width = 0;
    int height = 0;

    Eigen::Vector2i to_vector() const noexcept { return {width, height}; }
};

}  // namespace cc4h_vision

#endif  // RESOLUTION_HPP

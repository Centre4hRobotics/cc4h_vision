#ifndef COLORS_HPP
#define COLORS_HPP

namespace cc4h_vision {

constexpr double MAX_COLOR = 255;
struct Color {
    double red = 0, green = 0, blue = 0, alpha = MAX_COLOR;
};

}  // namespace cc4h_vision

#endif  // COLORS_HPP

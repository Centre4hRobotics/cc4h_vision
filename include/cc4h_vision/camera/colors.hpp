#ifndef COLORS_HPP
#define COLORS_HPP

namespace cc4h_vision {

struct Color {
    double r, g, b, a;

    Color(double r, double g, double b) noexcept : r(r), g(g), b(b), a(255) {}
    Color(double r, double g, double b, double a) noexcept
        : r(r), g(g), b(b), a(a) {}
};

}  // namespace cc4h_vision

#endif  // COLORS_HPP

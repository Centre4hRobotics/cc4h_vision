#ifndef COLORS_HPP
#define COLORS_HPP

namespace cc4h_vision {

constexpr double MAX_COLOR = 255;

/**
 * @brief Represents the color used to paint the detection box on the UI
 * 
 */
struct Color {
    double red = 0, green = 0, blue = 0, alpha = MAX_COLOR;

    static const Color RED;
    static const Color GREEN;
    static const Color BLUE;
    static const Color CYAN;
    static const Color MAGENTA;
    static const Color YELLOW;
};

/**
 * @brief Aliases to commonly used colors
 * 
 */
inline const Color Color::RED{.red = MAX_COLOR};
inline const Color Color::GREEN{.green = MAX_COLOR};
inline const Color Color::BLUE{.blue = MAX_COLOR};
inline const Color Color::CYAN{.green = MAX_COLOR, .blue = MAX_COLOR};
inline const Color Color::MAGENTA{.red = MAX_COLOR, .blue = MAX_COLOR};
inline const Color Color::YELLOW{.red = MAX_COLOR, .green = MAX_COLOR};

}  // namespace cc4h_vision

#endif  // COLORS_HPP

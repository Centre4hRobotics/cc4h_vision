#ifndef CC4H_VISION_TIMESTAMP_HPP
#define CC4H_VISION_TIMESTAMP_HPP

#include <compare>

namespace cc4h_vision {

/**
 * @brief Represents an absolute timestamp derived from NetworkTables.
 */
class Timestamp {
    long timestamp;

public:
    /**
     * @brief Constructs a Timestamp with the current time from NetworkTables.
     * @detail
     */
    Timestamp() noexcept;

    /**
     * @brief Gets the numerical value of the timestamp. Not recommended for
     * general use.
     */
    [[nodiscard]] long getTimestamp() const noexcept;

    [[nodiscard]] auto operator<=>(const Timestamp& other) const noexcept =
        default;
};

}  // namespace cc4h_vision

#endif  // CC4H_VISION_TIMESTAMP_HPP

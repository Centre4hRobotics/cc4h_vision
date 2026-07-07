#ifndef CC4H_APRILTAG_FILTER_HPP
#define CC4H_APRILTAG_FILTER_HPP

#include <set>

#include "cc4h_vision/apriltag/apriltag.hpp"
#include "nlohmann/json.hpp"

namespace cc4h_vision {

struct TagFilter {
    std::set<unsigned int> list;
    enum class ListType { ALLOW, DENY } type;

    /**
     * @brief Constructs a no-op filter.
     */
    TagFilter() noexcept;
    /**
     * Constructs a filter from a JSON config.
     * @param json The JSON configuration. Must have either the key "allow" or
     * "deny", which contains a list of unsigned integers.
     */
    explicit TagFilter(const nlohmann::json& json) noexcept;

    /**
     * @brief Applies the filter in place.
     * @param tags The list of tags to apply the filter to, in place.
     */
    void operator()(std::vector<AprilTag>& tags) const noexcept;
};

}  // namespace cc4h_vision

#endif  // CC4H_APRILTAG_FILTER_HPP

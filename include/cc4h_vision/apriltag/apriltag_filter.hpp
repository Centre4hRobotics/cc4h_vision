#ifndef APRILTAG_FILTER_HPP
#define APRILTAG_FILTER_HPP

#include <set>

#include "cc4h_vision/apriltag/apriltag.hpp"
#include "nlohmann/json.hpp"

namespace cc4h_vision {

struct TagFilter {
    std::set<unsigned int> list;
    enum class ListType { ALLOW, DENY } type;

    TagFilter() noexcept;
    TagFilter(const nlohmann::json&) noexcept;

    void operator()(std::vector<AprilTag>&) const noexcept;
};

}  // namespace cc4h_vision

#endif  // APRILTAG_FILTER_HPP

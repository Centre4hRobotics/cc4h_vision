#include "cc4h_vision/apriltag/apriltag_filter.hpp"

#include <nlohmann/json.hpp>
#include <set>
#include <vector>

#include "cc4h_vision/apriltag/apriltag.hpp"

cc4h_vision::TagFilter::TagFilter() noexcept : type(ListType::DENY) {}
cc4h_vision::TagFilter::TagFilter(const nlohmann::json& json) noexcept {
    if (json.contains("allow") && json["allow"].is_array()) {
        type = ListType::ALLOW;
        list = json["allow"].get<std::set<unsigned int>>();
    } else if (json.contains("deny") && json["deny"].is_array()) {
        type = ListType::DENY;
        list = json["deny"].get<std::set<unsigned int>>();
    } else {
        type = ListType::DENY;
        list = {};
    }
}

void cc4h_vision::TagFilter::operator()(
    std::vector<cc4h_vision::AprilTag>& tags) const noexcept {
    if (type == ListType::ALLOW) {
        std::erase_if(tags, [this](const auto& tag) -> bool {
            return !list.contains(tag.id);
        });
    } else /*if (type == ListType::DENY)*/ {
        std::erase_if(tags, [this](const auto& tag) -> bool {
            return list.contains(tag.id);
        });
    }
}

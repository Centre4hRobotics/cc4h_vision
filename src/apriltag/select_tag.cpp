#include "cc4h_vision/apriltag/select_tag.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/camera.hpp"

std::vector<cc4h_vision::AprilTag>::iterator cc4h_vision::select_tag(
    std::vector<cc4h_vision::AprilTag>& tags,
    cc4h_vision::SelectAlgorithm algorithm, const cc4h_vision::Camera& camera,
    unsigned int id) {
    switch (algorithm) {
        case cc4h_vision::SelectAlgorithm::HIGHEST_ID:
            return std::ranges::max_element(tags, {}, &AprilTag::id);
            break;
        case cc4h_vision::SelectAlgorithm::LOWEST_ID:
            return std::ranges::min_element(tags, {}, &AprilTag::id);
            break;
        case cc4h_vision::SelectAlgorithm::MOST_CENTERED_PYTHAGORAS:
            return std::ranges::min_element(
                tags, {}, [&camera](const auto& tag) {
                    return (tag.center -
                            (camera.get_calibration().resolution.to_vector() /
                             2))
                        .squaredNorm();
                });
            break;
        case cc4h_vision::SelectAlgorithm::MOST_CENTERED_X:
            return std::ranges::min_element(
                tags, {}, [&camera](const auto& tag) {
                    return std::abs(
                        tag.center.x() -
                        (camera.get_calibration().resolution.width / 2.0));
                });
            break;
        case cc4h_vision::SelectAlgorithm::MOST_CENTERED_Y:
            return std::ranges::min_element(
                tags, {}, [&camera](const auto& tag) {
                    return std::abs(
                        tag.center.y() -
                        (camera.get_calibration().resolution.height / 2.0));
                });
            break;
        case cc4h_vision::SelectAlgorithm::SPECIFIC_ID:
            return std::ranges::find(tags, id, &AprilTag::id);
            break;
        default:
            throw std::runtime_error("Invalid SelectAlgorithm!");
    }
}

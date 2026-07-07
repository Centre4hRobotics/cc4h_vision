#ifndef SELECT_TAG_HPP
#define SELECT_TAG_HPP

#include <vector>

#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/camera.hpp"
namespace cc4h_vision {

enum class SelectAlgorithm {
    MOST_CENTERED_X,
    MOST_CENTERED_Y,
    MOST_CENTERED_PYTHAGORAS,
    LOWEST_ID,
    HIGHEST_ID,
    SPECIFIC_ID
};

[[nodiscard]] auto select_tag(std::vector<cc4h_vision::AprilTag>& tags,
                              SelectAlgorithm algorithm,
                              const cc4h_vision::Camera& camera,
                              unsigned int id = 0)
    -> std::vector<cc4h_vision::AprilTag>::iterator;

}  // namespace cc4h_vision

#endif  // SELECT_TAG_HPP

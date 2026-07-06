#include "cc4h_vision/apriltag/exceptions.hpp"

#include <ostream>

std::ostream& cc4h_vision::operator<<(
    std::ostream& os, cc4h_vision::PoseEstimationException exception) noexcept {
    switch (exception) {
        case cc4h_vision::PoseEstimationException::JUMP_TOO_LARGE:
            return os << "JUMP_TOO_LARGE";
        case cc4h_vision::PoseEstimationException::NOT_ENOUGH_TAGS:
            return os << "NOT_ENOUGH_TAGS";
        case cc4h_vision::PoseEstimationException::SOLVEPNP_FAILED:
            return os << "SOLVEPNP_FAILED";
        case cc4h_vision::PoseEstimationException::SOLVEPNP_CRASH:
            return os << "SOLVEPNP_CRASH";
        default:
            return os;
    }
}

#include "cc4h_vision/exceptions.hpp"

#include <ostream>

std::ostream& cc4h_vision::operator<<(
    std::ostream& ostream,
    cc4h_vision::PoseEstimationException exception) noexcept {
    switch (exception) {
        case cc4h_vision::PoseEstimationException::JUMP_TOO_LARGE:
            return ostream << "JUMP_TOO_LARGE";
        case cc4h_vision::PoseEstimationException::NOT_ENOUGH_TAGS:
            return ostream << "NOT_ENOUGH_TAGS";
        case cc4h_vision::PoseEstimationException::SOLVEPNP_FAILED:
            return ostream << "SOLVEPNP_FAILED";
        case cc4h_vision::PoseEstimationException::SOLVEPNP_CRASH:
            return ostream << "SOLVEPNP_CRASH";
        default:
            return ostream;
    }
}

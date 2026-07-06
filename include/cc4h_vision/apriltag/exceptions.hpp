#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <ostream>
#include <string>

namespace cc4h_vision {

enum class PoseEstimationException {
    NOT_ENOUGH_TAGS,
    SOLVEPNP_FAILED,
    SOLVEPNP_CRASH,
    JUMP_TOO_LARGE
};

std::ostream& operator<<(std::ostream& os,
                         PoseEstimationException exception) noexcept;

}  // namespace cc4h_vision

#endif  // EXCEPTIONS_HPP

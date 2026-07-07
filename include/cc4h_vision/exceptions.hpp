#ifndef CC4H_EXCEPTIONS_HPP
#define CC4H_EXCEPTIONS_HPP

#include <ostream>

namespace cc4h_vision {

enum class PoseEstimationException {
    NOT_ENOUGH_TAGS,
    SOLVEPNP_FAILED,
    SOLVEPNP_CRASH,
    JUMP_TOO_LARGE
};

std::ostream& operator<<(std::ostream& ostream,
                         PoseEstimationException exception) noexcept;

}  // namespace cc4h_vision

#endif  // CC4H_EXCEPTIONS_HPP

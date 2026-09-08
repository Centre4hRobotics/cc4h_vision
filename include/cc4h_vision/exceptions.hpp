#ifndef CC4H_EXCEPTIONS_HPP
#define CC4H_EXCEPTIONS_HPP

#include <ostream>

namespace cc4h_vision {

/**
 * @brief Enum class that describes all possible pose estimation error codes.
 * 
 */
enum class PoseEstimationException {
    NOT_ENOUGH_TAGS,
    SOLVEPNP_FAILED,
    SOLVEPNP_CRASH,
    JUMP_TOO_LARGE
};

/**
 * @brief Operator to help stringify exceptions related to pose estimation.
 * 
 * @param ostream Output stream
 * @param exception Exception object
 * @return std::ostream& 
 */
std::ostream& operator<<(std::ostream& ostream,
                         PoseEstimationException exception) noexcept;

}  // namespace cc4h_vision

#endif  // CC4H_EXCEPTIONS_HPP

#ifndef CC4H_FIELD_HPP
#define CC4H_FIELD_HPP

#include "Eigen/Geometry"
#include "nlohmann/json.hpp"

namespace cc4h_vision {
class Field {
private:
    std::map<unsigned int, Eigen::Isometry3d>
        tags;  // A map of tag IDs to their global poses.

public:
    /**
     * @brief Constructs a field from a JSON configuration.
     */
    Field(const nlohmann::json& json) noexcept;

    /**
     * @brief Gets the global/field pose of an AprilTag
     * @param tag_id The AprilTag's ID
     * @returns If the AprilTag has a global pose, its pose, else
     * `std::nullopt`.
     */
    auto operator[](unsigned int tag_id) const noexcept
        -> std::optional<Eigen::Isometry3d>;
};
}  // namespace cc4h_vision

#endif  // CC4H_FIELD_HPP

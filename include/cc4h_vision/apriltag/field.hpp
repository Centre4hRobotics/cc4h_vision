#ifndef FIELD_HPP
#define FIELD_HPP

#include "Eigen/Geometry"
#include "nlohmann/json.hpp"

namespace cc4h_vision {
class Field {
private:
    std::map<unsigned int, Eigen::Isometry3d> tags;

public:
    Field(const nlohmann::json&) noexcept;
    Eigen::Isometry3d operator[](unsigned int i) const;
    bool has_tag(unsigned int i) const noexcept;
};
}  // namespace cc4h_vision

#endif  // FIELD_HPP

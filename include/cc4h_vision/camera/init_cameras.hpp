#ifndef INIT_CAMERAS_HPP
#define INIT_CAMERAS_HPP

#include <string>
#include <vector>

#include "cc4h_vision/camera/camera.hpp"
namespace cc4h_vision {

[[nodiscard]]
std::vector<Camera> initialize_cameras(const std::string& settings,
                                       const std::string& calibration);

}  // namespace cc4h_vision

#endif  // INIT_CAMERAS_HPP

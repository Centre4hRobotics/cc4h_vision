#ifndef INIT_CAMERAS_HPP
#define INIT_CAMERAS_HPP

#include <filesystem>
#include <vector>

#include "cc4h_vision/camera/camera.hpp"
namespace cc4h_vision {

[[nodiscard]]
std::vector<Camera> initialize_cameras(std::filesystem::path settings,
                                       std::filesystem::path calibration);

}  // namespace cc4h_vision

#endif  // INIT_CAMERAS_HPP

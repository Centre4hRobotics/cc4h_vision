#ifndef INIT_CAMERAS_HPP
#define INIT_CAMERAS_HPP

#include <filesystem>
#include <vector>

#include "cc4h_vision/camera/camera.hpp"
namespace cc4h_vision {

/**
 * @brief Factory method to initialize cameras.
 * 
 * @param settings Path to JSON settings file
 * @param calibration Path to JSON calibration data file
 * @return std::vector<Camera> 
 */
[[nodiscard]]
std::vector<Camera> initialize_cameras(std::filesystem::path settings,
                                       std::filesystem::path calibration);

}  // namespace cc4h_vision

#endif  // INIT_CAMERAS_HPP

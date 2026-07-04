#include "cc4h_vision/camera/init_cameras.hpp"

#include <format>
#include <fstream>
#include <string>
#include <vector>

#include "cc4h_vision/camera/camera.hpp"
#include "nlohmann/json.hpp"

std::vector<cc4h_vision::Camera> cc4h_vision::initialize_cameras(
    const std::string& settings, const std::string& calibration) {
    std::vector<cc4h_vision::Camera> cameras;

    std::ifstream settings_file{settings};
    nlohmann::json settings_json = nlohmann::json::parse(settings_file);

    // Cameras
    std::ifstream calibration_file{calibration};
    nlohmann::json calibration_json = nlohmann::json::parse(calibration_file);

    std::size_t camera_count = settings_json["cameras"].size();
    cameras.reserve(camera_count);

    for (const nlohmann::json& camera : settings_json["cameras"]) {
        // calibration
        std::string_view calibration_profile =
            camera["calibration"].get<std::string_view>();
        if (!calibration_json.contains(calibration_profile)) {
            throw std::runtime_error(std::format(
                "Missing calibration profile \"{}\"", calibration_profile));
        }

        cc4h_vision::CameraCalibration camera_calibration{
            calibration_json[calibration_profile]};

        // capture settings
        nlohmann::json capture_settings = camera["capture"];

        // construct camera
        cameras.emplace_back(camera_calibration, camera["rotation"].get<int>(),
                             capture_settings);
    }

    return cameras;
}

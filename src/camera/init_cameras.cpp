#include "cc4h_vision/camera/init_cameras.hpp"

#include <filesystem>
#include <format>
#include <fstream>
#include <vector>

#include "cc4h_vision/camera/camera.hpp"
#include "nlohmann/json.hpp"

std::vector<cc4h_vision::Camera> cc4h_vision::initialize_cameras(
    std::filesystem::path settings, std::filesystem::path calibration) {
    std::vector<cc4h_vision::Camera> cameras;

    nlohmann::json settings_json;
    nlohmann::json calibration_json;
    {
        std::ifstream settings_file{settings};
        std::ifstream calibration_file{calibration};

        settings_json = nlohmann::json::parse(settings_file);
        calibration_json = nlohmann::json::parse(calibration_file);
    }
    // Cameras

    std::size_t camera_count = settings_json["cameras"].size();
    cameras.reserve(camera_count);

    for (const nlohmann::json& camera : settings_json["cameras"]) {
        // calibration
        auto calibration_profile =
            camera.value<std::string_view>("calibration", "");

        if (!calibration_json.contains(calibration_profile)) {
            throw std::runtime_error(std::format(
                "Missing calibration profile \"{}\"", calibration_profile));
        }

        cc4h_vision::CameraCalibration camera_calibration{
            calibration_json[calibration_profile]};

        // Get capture settings
        nlohmann::json capture_settings = camera["capture"];

        // Construct camera
        cameras.emplace_back(camera_calibration, camera.value("rotation", 0),
                             camera.value("index", 0), capture_settings);
    }

    return cameras;
}

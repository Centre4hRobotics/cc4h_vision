#include <format>
#include <fstream>
#include <functional>
#include <iostream>
#include <mutex>
#include <ostream>
#include <thread>
#include <vector>

#include "cc4h_vision/network/network_tables.hpp"
#include "cc4h_vision/vision.hpp"
#include "nlohmann/json.hpp"

void run(const nlohmann::json& settings, cc4h_vision::Camera& camera,
         cc4h_vision::NetworkTable& main_table,
         std::mutex& init_mutex) noexcept {
    // init
    init_mutex.lock();
    cc4h_vision::AprilTagDetector detector{1};

    cc4h_vision::TagFilter filter{settings};

    cc4h_vision::MultiTagPoseEstimator multitag{camera.get_calibration()};

    cc4h_vision::NetworkTable& table =
        main_table.get_subtable(std::format("cam{}", camera.get_index()));

    cc4h_vision::VideoStream stream{std::format("Video{}", camera.get_index()),
                                    camera.get_calibration().resolution};

    Eigen::Isometry3d global_pose;
    init_mutex.unlock();
    // Main loop
    while (true) {
        camera.update();
        cc4h_vision::Frame& raw_image = camera.get_raw_frame();

        // get tags
        std::vector<cc4h_vision::AprilTag> tags =
            detector.detect(camera.get_gray_frame());

        // filter tags
        filter(tags);

        auto best_tag = cc4h_vision::select_tag(
            tags, cc4h_vision::SelectAlgorithm::MOST_CENTERED_X, camera);

        for (const auto& tag : tags) {
            tag.draw(raw_image, cc4h_vision::Color::CYAN);
        }

        // pass tags into multitag
        if (auto pose_opt = multitag(tags)) {
            global_pose = *pose_opt;
        }

        // pass pose into networktables
        stream.push(raw_image);

        table["Global Pose"] = global_pose;
        table["Tag IDs"] =
            tags |
            std::views::transform([](const auto& tag) { return tag.id; }) |
            std::ranges::to<std::vector<long>>();

        if (best_tag != tags.end()) {
            if (auto best_tag_pose = best_tag->calculate_camera_to_tag(
                    camera.get_calibration())) {
                table["Best Tag Pose"] = *best_tag_pose;

                table["Best Tag ID"] = best_tag->id;
            } else {
                std::cerr << best_tag_pose.error() << std::endl;
            }
        }
    }
}

int main() {
    // init
    nlohmann::json settings;
    {
        std::ifstream file{"examples/settings.json"};
        settings = nlohmann::json::parse(file);
    }

    cc4h_vision::NetworkTable table{settings.value("team", 0), "vision",
                                    settings.value("is_table_host", false)};

    std::vector<cc4h_vision::Camera> cameras = cc4h_vision::initialize_cameras(
        "examples/settings.json", "examples/calibration.json");

    std::mutex init_mutex;

    std::vector<std::jthread> threads;
    threads.reserve(cameras.size());

    for (auto& camera : cameras) {
        threads.emplace_back(run, std::cref(settings), std::ref(camera),
                             std::ref(table), std::ref(init_mutex));
    }

    while (true) {
    };
}

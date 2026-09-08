#include <Eigen/Geometry>
#include <fstream>
#include <nlohmann/json.hpp>
#include <vector>

#include "cc4h_vision/vision.hpp"

using json = nlohmann::json;
using namespace cc4h_vision;

int main() {
    json settings;
    {
        std::ifstream file{"examples/settings.json"};
        settings = nlohmann::json::parse(file);
    }

    std::vector<cc4h_vision::Camera> cameras = cc4h_vision::initialize_cameras(
        "examples/settings.json", "examples/calibration.json");

    AprilTagDetector detector{4};

    TagFilter filter{settings};

    cc4h_vision::MultiTagPoseEstimator multitag{cameras[0].get_calibration()};

    cc4h_vision::NetworkTable table{settings.value("team", 0), "vision",
                                    settings.value("is_table_host", false)};

    cc4h_vision::VideoStream stream{"Video",
                                    cameras[0].get_calibration().resolution};

    Eigen::Isometry3d global_pose;

    // Main loop
    while (true) {
        // Update image
        cameras[0].update();
        cc4h_vision::Frame& raw_image = cameras[0].get_raw_frame();

        // get tags
        std::vector<cc4h_vision::AprilTag> tags =
            detector.detect(cameras[0].get_gray_frame());

        // filter tags
        filter(tags);

        auto best_tag = cc4h_vision::select_tag(
            tags, cc4h_vision::SelectAlgorithm::MOST_CENTERED_X, cameras[0]);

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
            auto best_tag_pose =
                best_tag->calculate_camera_to_tag(cameras[0].get_calibration());

            table["Best Tag Pose"] = *best_tag_pose;

            table["Best Tag ID"] = best_tag->id;
        }
    }
}

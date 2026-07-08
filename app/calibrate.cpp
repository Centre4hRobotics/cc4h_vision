
#include <Eigen/Core>
#include <chrono>
#include <exception>
#include <iostream>
#include <mutex>
#include <nlohmann/json.hpp>
#include <opencv2/aruco/charuco.hpp>
#include <opencv2/calib3d.hpp>
#include <opencv2/core.hpp>
#include <opencv2/core/cvstd_wrapper.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect/aruco_board.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>
#include <opencv2/objdetect/charuco_detector.hpp>
#include <ratio>
#include <thread>
#include <vector>

#include "cc4h_vision/camera/camera.hpp"
#include "cc4h_vision/camera/camera_calibration.hpp"
#include "cc4h_vision/camera/frame.hpp"
#include "cc4h_vision/network/video_stream.hpp"
#include "cc4h_vision/vision.hpp"

cv::Ptr<cv::aruco::CharucoBoard> gen_board() {
    cv::aruco::Dictionary dict =
        cv::aruco::getPredefinedDictionary(cv::aruco::DICT_5X5_100);

    int rows = 8;
    int cols = 11;

    float square_size = 0.020f;
    float marker_size = 0.015f;

    cv::Ptr<cv::aruco::CharucoBoard> board =
        cv::makePtr<cv::aruco::CharucoBoard>(cv::Size{cols, rows}, square_size,
                                             marker_size, dict);

    return board;
}

struct CalibrationResults {
    std::mutex mtx;
    cc4h_vision::CameraCalibration calibration;
    double error = 100;
};

struct TotalCharucoDetections {
    std::vector<std::vector<cv::Point2f>> corners;
    std::vector<std::vector<int>> ids;
    std::vector<std::vector<cv::Point2f>> marker_corners;
};
struct CharucoDetections {
    std::vector<cv::Point2f> corners;
    std::vector<int> ids;
    std::vector<std::vector<cv::Point2f>> marker_corners;
};

void calibrate(const TotalCharucoDetections& detections,
               cc4h_vision::Resolution resolution,
               cv::Ptr<cv::aruco::CharucoBoard> board,
               CalibrationResults& results) {
    std::vector<cv::Vec3d> rvecs;
    std::vector<cv::Vec3d> tvecs;

    cv::Matx33d intrinsic;
    cv::Mat distortion;

    double rms = cv::aruco::calibrateCameraCharuco(
        detections.corners, detections.ids, board,
        cv::Size{resolution.width, resolution.height}, intrinsic, distortion,
        rvecs, tvecs);

    std::lock_guard lock(results.mtx);
    results.calibration.distortion = distortion;
    results.calibration.intrinsic = intrinsic;
    results.error = rms;
}

CharucoDetections detect(const cv::Mat& frame,
                         const cv::aruco::CharucoDetector& detector) {
    CharucoDetections dets;
    detector.detectBoard(frame, dets.corners, dets.ids, dets.marker_corners);

    return dets;
}

void image_thread(TotalCharucoDetections& total_detections,
                  std::mutex& total_det_mutex, CalibrationResults& results,
                  const cc4h_vision::Frame* frame, std::mutex& frame_mutex,
                  cv::Ptr<cv::aruco::CharucoBoard> board) {
    auto detector = cv::aruco::CharucoDetector(*board);

    while (true) {
        std::cout << "[Take Image] ";
        std::cin.get();
        std::cout << "Took Image" << std::endl;

        try {
            std::scoped_lock lock(frame_mutex, total_det_mutex);
            CharucoDetections detections = detect(frame->data, detector);

            if (!detections.ids.empty()) {
                total_detections.corners.push_back(detections.corners);
                total_detections.ids.push_back(detections.ids);
                total_detections.marker_corners.insert_range(
                    total_detections.marker_corners.cend(),
                    detections.marker_corners);
            }

            if (!total_detections.ids.empty()) {
                calibrate(total_detections, frame->resolution, board, results);
                std::cout << results.error;
            }
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }
}

cv::Scalar get_golden_ratio_color(int frame_index) {
    double golden_ratio_conjugate = 0.618033988749895;
    double hue = std::fmod(frame_index * golden_ratio_conjugate, 1.0) * 360.0;

    // Quick HSV to BGR conversion
    double h_prime = hue / 60.0;
    double x = 255 * (1.0 - std::abs(std::fmod(h_prime, 2.0) - 1.0));
    if (h_prime < 1) {
        return {x, 255, 0};
    }
    if (h_prime < 2) {
        return {255, x, 0};
    }
    if (h_prime < 3) {
        return {255, 0, x};
    }
    if (h_prime < 4) {
        return {x, 0, 255};
    }
    if (h_prime < 5) {
        return {0, x, 255};
    }
    return {0, 255, x};
}

int main() {
    cc4h_vision::Resolution res{.width = 1920, .height = 1080};
    CalibrationResults results;
    TotalCharucoDetections total_detections;
    std::mutex total_det_mutex;

    auto board = gen_board();
    cc4h_vision::NetworkTables table{4027, "vision", true};
    cc4h_vision::VideoStream stream{"Video", res};

    std::string capture_string = std::format(R"(
    {{
        "type": "opencv",
        "resolution": {{ "x": {}, "y": {} }},
        "color": false,
        "camera_index": 0
    }})",
                                             res.width, res.height);
    std::string calibration_string = std::format(R"(
    {{
        "resolution": {{
            "x": {},
            "y": {}
        }}
    }})",
                                                 res.width, res.height);

    cc4h_vision::Camera cam{cc4h_vision::CameraCalibration(
                                nlohmann::json::parse(calibration_string)),
                            0, nlohmann::json::parse(capture_string)};
    cam.update();
    cc4h_vision::Frame frame = cam.get_raw_frame();
    std::mutex frame_mutex;

    std::jthread image{image_thread,
                       std::ref(total_detections),
                       std::ref(total_det_mutex),
                       std::ref(results),
                       &frame,
                       std::ref(frame_mutex),
                       board};

    while (true) {
        {
            {
                std::lock_guard lock(frame_mutex);
                {
                    std::lock_guard lock2(total_det_mutex);
                    for (int i = 0; i < total_detections.marker_corners.size();
                         i++) {
                        for (int j = 0; j < 4; j++) {
                            cv::line(frame.data,
                                     total_detections.marker_corners[i][j],

                                     total_detections
                                         .marker_corners[i][j == 3 ? 0 : j + 1],
                                     get_golden_ratio_color(i));
                        }
                    }
                }
                table["rms"] = results.error;
                stream.push(frame);
                cam.update();
                frame = cam.get_raw_frame();
            }
            std::this_thread::sleep_for(
                std::chrono::duration<int, std::ratio<1, 30>>(1));
        }
    }
}

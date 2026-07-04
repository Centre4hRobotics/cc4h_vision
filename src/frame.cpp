#include "cc4h_vision/camera/frame.hpp"

#include "cc4h_vision/camera/resolution.hpp"

cc4h_vision::Frame::Frame(bool color, Resolution resolution) noexcept {
    data =
        cv::Mat{resolution.height, resolution.width, color ? CV_8UC3 : CV_8UC1};
}

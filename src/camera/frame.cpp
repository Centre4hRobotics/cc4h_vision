#include "cc4h_vision/camera/frame.hpp"

cc4h_vision::Frame::Frame(bool color, Resolution resolution) noexcept
    : resolution(std::move(resolution)),
      data(cv::Mat(resolution.height, resolution.width,
                   color ? CV_8UC3 : CV_8UC1)) {}

#ifndef VIDEO_STREAM_HPP
#define VIDEO_STREAM_HPP

#include <opencv2/core/mat.hpp>

#include "cc4h_vision/camera/frame.hpp"
#include "cc4h_vision/camera/resolution.hpp"
#include "cscore_cv.h"

namespace cc4h_vision {

class VideoStream {
    cs::CvSource cv_source;
    Resolution res;
    cv::Mat image;

public:
    VideoStream(const std::string& stream_name, Resolution resolution) noexcept;
    void push(Frame& frame) noexcept;
};

}  // namespace cc4h_vision

#endif  // VIDEO_STREAM_HPP

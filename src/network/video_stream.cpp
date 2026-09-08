#include "cc4h_vision/network/video_stream.hpp"

#include <cscore_cpp.h>

#include <opencv2/imgproc.hpp>
#include <string>

#include "cc4h_vision/camera/frame.hpp"
#include "cscore_c.h"

cc4h_vision::VideoStream::VideoStream(const std::string& stream_name,
                                      Resolution resolution) noexcept
    : res(resolution) {
    // create source
}

void cc4h_vision::VideoStream::push(const Frame& frame) noexcept {
    if (frame.data.empty()) {
        return;
    }

    cv_source.PutFrame(image);
}

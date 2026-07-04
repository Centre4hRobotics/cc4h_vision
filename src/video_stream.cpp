#include "cc4h_vision/network/video_stream.hpp"

#include <opencv2/imgproc.hpp>
#include <string>

#include "cameraserver/CameraServer.h"
#include "cc4h_vision/camera/frame.hpp"
#include "cc4h_vision/camera/resolution.hpp"

cc4h_vision::VideoStream::VideoStream(const std::string& stream_name,
                                      Resolution resolution) noexcept
    : cv_source(frc::CameraServer::PutVideo(stream_name, resolution.width,
                                            resolution.height)),
      res(resolution) {}

void cc4h_vision::VideoStream::push(Frame& frame) noexcept {
    if (frame.data.empty()) {
        return;
    }

    if (frame.data.cols != res.width || frame.data.rows != res.height) {
        cv::resize(frame.data, image, {res.width, res.height});
    } else {
        image = frame.data;
    }

    cv_source.PutFrame(image);
}

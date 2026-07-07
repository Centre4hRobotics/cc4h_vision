#include "cc4h_vision/apriltag/apriltag_detector.hpp"

#include <opencv2/core/matx.hpp>
#include <vector>

extern "C" {
#include "apriltag.h"
#include "common/zarray.h"
#include "tag36h11.h"
}
apriltag_family_t* cc4h_vision::AprilTagDetector::tag_family =
    tag36h11_create();

cc4h_vision::AprilTagDetector::AprilTagDetector(unsigned int threads) noexcept
    : detector(apriltag_detector_create()) {
    apriltag_detector_add_family(detector, tag_family);

    detector->quad_sigma = 0.5;
    detector->quad_decimate = 1;
    detector->nthreads = static_cast<int>(threads);

    detector->qtp.min_cluster_pixels = 5;
    detector->qtp.critical_rad = 0.79;
}

std::vector<cc4h_vision::AprilTag> cc4h_vision::AprilTagDetector::detect(
    const cc4h_vision::Frame& gray) const noexcept {
    image_u8_t img_header = {.width = gray.data.cols,
                             .height = gray.data.rows,
                             .stride = static_cast<int>(gray.data.step[0]),
                             .buf = gray.data.data};

    zarray_t* detections = apriltag_detector_detect(detector, &img_header);

    std::vector<AprilTag> out;
    out.reserve(zarray_size(detections));

    for (int i = 0; i < zarray_size(detections); i++) {
        apriltag_detection_t* det = nullptr;

        zarray_get(detections, i, &det);

        out.emplace_back(det);
    }

    apriltag_detections_destroy(detections);

    return out;
}

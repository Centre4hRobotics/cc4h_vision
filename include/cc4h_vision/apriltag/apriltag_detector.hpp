#ifndef APRILTAG_DETECTOR_HPP
#define APRILTAG_DETECTOR_HPP

#include <vector>

#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/frame.hpp"

extern "C" {
#include "apriltag.h"
}

namespace cc4h_vision {

class AprilTagDetector {
public:
    static apriltag_family_t* tag_family;

private:
    apriltag_detector_t* detector;

public:
    AprilTagDetector(unsigned int threads) noexcept;
    std::vector<AprilTag> detect(const Frame&) const noexcept;
};

}  // namespace cc4h_vision

#endif

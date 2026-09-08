#ifndef CC4H_APRILTAG_DETECTOR_HPP
#define CC4H_APRILTAG_DETECTOR_HPP

#include <vector>

#include "cc4h_vision/apriltag/apriltag.hpp"
#include "cc4h_vision/camera/frame.hpp"

extern "C" {
#include "apriltag/apriltag.h"
}

namespace cc4h_vision {

class AprilTagDetector {
public:
    static apriltag_family_t* tag_family;

private:
    apriltag_detector_t* detector;

public:
    /**
     * @brief Constructs an AprilTagDetector for tag family 36h11.
     * @param threads The number of threads to use for detection. More will be
     * faster, up to the number of physical threads on the device.
     */
    explicit AprilTagDetector(unsigned int threads) noexcept;
    /**
     * @brief Detects AprilTags visible in an image.
     * @param gray_image A grayscale image which will be searched for tags.
     * @returns A vector of detected tags. This may be empty, and is in no
     * particular order.
     */
    [[nodiscard]]
    auto detect(const Frame& gray_image) const noexcept
        -> std::vector<AprilTag>;
};

}  // namespace cc4h_vision

#endif  // CC4H_APRILTAG_HPP

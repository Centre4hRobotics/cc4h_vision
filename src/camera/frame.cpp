#include "cc4h_vision/camera/frame.hpp"

#include <algorithm>
#include <cstddef>
#include <vector>

cc4h_vision::Frame::Frame(cc4h_vision::Resolution resolution, int channels,
                          std::size_t stride_in) noexcept
    : resolution(resolution),
      stride(std::max<std::size_t>(
          stride_in, static_cast<std::size_t>(resolution.width * channels))),
      channels(channels),
      data(resolution.height * stride) {}

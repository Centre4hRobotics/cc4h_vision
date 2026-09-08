#include "cc4h_vision/math/timestamp.hpp"

#include "ntcore_cpp.h"

cc4h_vision::Timestamp::Timestamp() noexcept : timestamp(nt::Now()) {}

long cc4h_vision::Timestamp::getTimestamp() const noexcept { return timestamp; }

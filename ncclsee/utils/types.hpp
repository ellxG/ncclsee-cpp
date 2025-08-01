#pragma once

#include <chrono>

namespace ncclsee::v4 {
using op_type_t = uint8_t; // Values in <nccl/profiler.h> enum

using ref_count_t = std::size_t;
using id_t = std::size_t;

using clock_t = std::chrono::system_clock;
using time_point_t = std::chrono::time_point<clock_t>;
} // namespace ncclsee::v4
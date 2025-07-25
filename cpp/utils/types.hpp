#pragma once

#include <chrono>

namespace ncclsee
{
    using op_type_t = uint8_t; // Values in <nccl/profiler.h> enum
    
    using ref_count_t = std::size_t;
    using id_t = std::size_t;

    using time_point_t = std::chrono::time_point<std::chrono::steady_clock>;
}
#pragma once

#include <ctime>

#include <chrono>
#include <string>

#include "ncclsee/v4/utils/types.hpp"

namespace ncclsee::v4::utils {

inline auto time_point_to_fmt(const ncclsee::v4::time_point_t &time_point,
                              const char *format = "%Y-%m-%d %H:%M:%S")
    -> std::string {
    const auto point_time_t = ncclsee::v4::clock_t::to_time_t(time_point);
    std::tm *tm = std::localtime(&point_time_t);
    char time_buffer[64]; // Buffer for formatted time string
    std::strftime(time_buffer, sizeof(time_buffer), format, tm);
    return std::string(time_buffer);
}

inline auto ptimers_to_secs(const uint64_t &begin, const uint64_t &end) -> double {
    // 1 tick = 1 ns
    return static_cast<double>(end - begin) / 1e9; // Convert to seconds
}

} // namespace ncclsee::v4::utils
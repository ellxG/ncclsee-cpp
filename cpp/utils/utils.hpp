#pragma once

#include <ctime>

#include <chrono>
#include <string>

namespace ncclsee::utils {

inline auto time_point_to_fmt(const std::chrono::system_clock::time_point &time_point,
                              const char *format = "%Y-%m-%d %H:%M:%S") {
    const auto point_time_t =
        std::chrono::system_clock::to_time_t(time_point);
    std::tm *tm = std::localtime(&point_time_t);
    char time_buffer[20];
    std::strftime(time_buffer, sizeof(time_buffer), format, tm);
    return std::string(time_buffer);
}

} // namespace ncclsee::utils
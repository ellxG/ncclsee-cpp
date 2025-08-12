#pragma once

#include <unistd.h>

#include <cstring>
#include <ctime>

#include <chrono>
#include <string>

#include <cuda_runtime.h>

#include "ncclsee/utils/types.hpp"

namespace ncclsee::v4::utils {
static const auto START_TIME = time_point_t::clock::now();

inline auto hostname() {
    char hostname[1024];
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        std::strncpy(hostname, "unknown", sizeof(hostname) - 1);
        hostname[sizeof(hostname) - 1] = '\0';
    }
    return std::string(hostname);
}

inline auto device_id() {
    int cuda_device_id = 0;
    if (cudaGetDevice(&cuda_device_id) != cudaSuccess) {
        return -1; // Return -1 if device ID cannot be retrieved
    }
    return cuda_device_id >= 0 ? cuda_device_id : -1;
}

inline auto device_id_str() {
    const auto id = device_id();
    return id >= 0 ? std::to_string(id) : "unknown";
}

inline auto time_point_to_fmt(const ncclsee::v4::time_point_t &time_point,
                              const char *format = "%Y-%m-%d %H:%M:%S")
    -> std::string {
    const auto point_time_t = ncclsee::v4::clock_t::to_time_t(time_point);
    const std::tm *tm = std::localtime(&point_time_t);
    char time_buffer[64]; // Buffer for formatted time string
    std::strftime(time_buffer, sizeof(time_buffer), format, tm);
    return {time_buffer};
}

inline auto ns_since_start(const ncclsee::v4::time_point_t &time_point)
    -> uint64_t {
    static constexpr auto S_to_NS = 1e9;
    const auto duration = time_point - START_TIME;
    return std::chrono::duration<double>(duration).count() * S_to_NS;
}

inline auto us_since_start(const ncclsee::v4::time_point_t &time_point)
    -> uint64_t {
    static constexpr auto S_to_US = 1e6; // 1 second = 1,000,000 microseconds
    const auto duration = time_point - START_TIME;
    return std::chrono::duration<double>(duration).count() * S_to_US;
}

inline auto ptimers_to_secs(const uint64_t &begin, const uint64_t &end)
    -> double {
    // 1 tick = 1 ns
    return static_cast<double>(end - begin) / 1e9; // Convert to seconds
}

} // namespace ncclsee::v4::utils
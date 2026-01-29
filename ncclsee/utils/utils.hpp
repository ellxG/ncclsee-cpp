#pragma once

#include <sys/syscall.h>
#include <unistd.h>

#include <cstring>
#include <ctime>

#include <chrono>
#include <string>

#include <cuda_runtime.h>

#include "ncclsee/utils/types.hpp"

namespace ncclsee::utils {

inline auto hostname() {
    char hostname[1024];
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        std::strncpy(hostname, "unknown", sizeof(hostname) - 1);
        hostname[sizeof(hostname) - 1] = '\0';
    }
    return std::string(hostname);
}

inline auto getpid() { return ::getpid(); }

inline auto gettid() {
#ifdef NCCLSEE_HAVE_GETTID
    return ::gettid();
#else
    return static_cast<pid_t>(syscall(SYS_gettid));
#endif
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

inline auto comm_hash_to_str(const uint64_t comm_hash) {
    std::string hash_str(16, '0');
    std::snprintf(&hash_str[0], hash_str.size() + 1, "%016lx", comm_hash);
    return hash_str;
}

inline auto time_point_to_fmt(const time_point_t &time_point,
                              const char *format = "%Y-%m-%d %H:%M:%S")
    -> std::string {
    const auto point_time_t = clock_t::to_time_t(time_point);
    const std::tm *tm = std::localtime(&point_time_t);
    char time_buffer[64]; // Buffer for formatted time string
    std::strftime(time_buffer, sizeof(time_buffer), format, tm);
    return {time_buffer};
}

template <typename DurationType = std::chrono::nanoseconds>
auto since_epoch(const time_point_t &time_point) -> uint64_t {
    const auto duration = time_point.time_since_epoch();
    return std::chrono::duration_cast<DurationType>(duration).count();
}

inline auto ns_since_epoch(const time_point_t &time_point) -> uint64_t {
    return since_epoch<std::chrono::nanoseconds>(time_point);
}

inline auto us_since_epoch(const time_point_t &time_point) -> uint64_t {
    return since_epoch<std::chrono::microseconds>(time_point);
}

inline auto ptimers_to_secs(const uint64_t &begin, const uint64_t &end)
    -> double {
    // 1 tick = 1 ns
    return static_cast<double>(end - begin) / 1e9; // Convert to seconds
}

} // namespace ncclsee::utils
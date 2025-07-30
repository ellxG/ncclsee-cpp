#pragma once

#include <spdlog/cfg/env.h>
#include <spdlog/spdlog.h>

#include <cuda_runtime.h>

namespace ncclsee::v4 {
namespace logger = spdlog;

const int ncclsee_init_logger = []() {
    // Change the default log level to error
    // (from [trace, debug, info, warn, error, critical])
    logger::set_level(spdlog::level::err);

    // Change the default format to include the device ID and hostname
    const char *device_id = []() {
        int cudaDev = 0;
        if (cudaGetDevice(&cudaDev) != cudaSuccess) {
            return "unknown";
        }
        return cudaDev >= 0 ? std::to_string(cudaDev).c_str() : "unknown";
    }();

    const char *hostname = []() {
        static char hostname[1024];
        if (gethostname(hostname, sizeof(hostname)) != 0) {
            strncpy(hostname, "unknown", sizeof(hostname));
        }
        return hostname;
    }();

    logger::set_pattern(logger::fmt_lib::format(
        "%^[%Y-%m-%d %H:%M:%S.%e] [host: {}] [device: {}] [NCCLSEE]%$ %v",
        hostname ? hostname : "unknown", device_id ? device_id : "unknown"));

    // Load environment variable for log level
    logger::cfg::load_env_levels("NCCLSEE_LOG_LEVEL");

    return 0;
}();

} // namespace ncclsee::v4

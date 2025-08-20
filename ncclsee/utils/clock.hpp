#pragma once

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/types.hpp"

#include "ncclsee/utils/clock_gpu.hpp"

namespace ncclsee::utils {
inline auto gpu_clock_offset() -> int64_t {
    static constexpr auto NUM_SAMPLES = 100;

    static constexpr auto SAMPLE_INTERVAL = std::chrono::seconds(1);
    static time_point_t last_sample = {};

    static int64_t offset = 0;

    if (last_sample + SAMPLE_INTERVAL > time_point_t::clock::now()) {
        // If the last sample was taken recently, return the cached offset
        return offset;
    }

    offset = 0;
    for (size_t i = 0; i < NUM_SAMPLES; ++i) {
        const auto now_cpu =
            std::chrono::time_point_cast<std::chrono::nanoseconds>(
                time_point_t::clock::now())
                .time_since_epoch()
                .count();
        const auto now_gpu = gpu_now();
        offset += (now_cpu - now_gpu);
    }
    offset /= NUM_SAMPLES;

    last_sample = time_point_t::clock::now();

    logger::debug("Update GPU clock offset: {} ns", offset);

    return offset;
}
} // namespace ncclsee::utils

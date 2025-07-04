#pragma once

#include <chrono>
#include <iostream>

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include "common.hpp"
#include "env_vars.hpp"
#include "utils.hpp"

namespace ncclsee {

static const char plugin_name[32] = "NCCLSEE Profiler";

static const int defaultEActivationMask =
    ncclProfileColl | ncclProfileP2p | ncclProfileProxyOp;

static std::chrono::time_point<std::chrono::system_clock> start_time;

_ncclsee_hidden ncclResult_t init(void **context, int *eActivationMask) {
    start_time = std::chrono::system_clock::now();
    const auto time_str =
        utils::time_point_to_fmt(start_time, "%Y-%m-%d %H:%M:%S");
    std::clog << "NCCLSEE Profiler initialized at " << time_str << '\n';
    return ncclSuccess;
}

_ncclsee_hidden ncclResult_t finalize(void *context) {
    auto end_time = std::chrono::system_clock::now();
    const auto duration =
        std::chrono::duration<double>(end_time - start_time).count();
    const auto time_str =
        utils::time_point_to_fmt(end_time, "%Y-%m-%d %H:%M:%S");
    std::clog << "NCCLSEE Profiler ended at " << time_str << " after "
              << duration << " s" << '\n';
    return ncclSuccess;
}

ncclResult_t event_start(void *context, void **eHandle,
                         ncclProfilerEventDescr_v2_t *eDescr) {
    auto time_point = std::chrono::system_clock::now();
    const auto time_str =
        utils::time_point_to_fmt(time_point, "%Y-%m-%d %H:%M:%S");
    std::clog << "NCCLSEE Profiler event started at " << time_str << '\n';
    return ncclSuccess;
}

ncclResult_t event_stop(void *eHandle) {
    auto time_point = std::chrono::system_clock::now();
    const auto time_str =
        utils::time_point_to_fmt(time_point, "%Y-%m-%d %H:%M:%S");
    std::clog << "NCCLSEE Profiler event stopped at " << time_str << '\n';
    return ncclSuccess;
}

ncclResult_t event_record(void *eHandle, ncclProfilerEventState_v2_t eState,
                          ncclProfilerEventStateArgs_v2_t *eStateArgs) {
    return ncclSuccess;
}

} // namespace ncclsee

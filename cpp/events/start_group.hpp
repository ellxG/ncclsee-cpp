#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "utils/env_vars.hpp"
#include "utils/utils.hpp"
#include "utils/logger.hpp"

namespace ncclsee::group {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v2_t *eDescr) {
    logger::debug("NCCLSEE Profiler event start for group");
    return ncclSuccess;
}
} // namespace ncclsee::group
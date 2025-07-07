#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "utils/env_vars.hpp"
#include "utils/utils.hpp"

namespace ncclsee::collectives {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v2_t *eDescr) {
    logger::debug("NCCLSEE Profiler event start for collective (name: {})",
                  eDescr->coll.name);
    return ncclSuccess;
}
} // namespace ncclsee::collectives
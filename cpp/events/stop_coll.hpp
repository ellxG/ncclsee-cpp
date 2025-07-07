#pragma once

#include <nccl/profiler.h>

#include <iostream>

#include "utils/env_vars.hpp"
#include "utils/utils.hpp"

namespace ncclsee::collectives {
inline ncclResult_t event_stop(void *eHandle) {
    const auto *eDescr =
        reinterpret_cast<ncclProfilerEventDescr_v2_t *>(eHandle);

    logger::debug("NCCLSEE Profiler event stop for collective (name: {})",
                  eDescr->coll.name);

    return ncclSuccess;
}
} // namespace ncclsee::collectives

#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "utils/env_vars.hpp"
#include "utils/utils.hpp"

namespace ncclsee::p2p {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v2_t *eDescr) {
    logger::debug("NCCLSEE Profiler event start for P2P ("
                  "name: {}, peer: {})",
                  eDescr->p2p.name, eDescr->p2p.peer);
    return ncclSuccess;
}
} // namespace ncclsee::p2p
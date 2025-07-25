#pragma once

#include <nccl/profiler.h>

#include <iostream>

#include "utils/env_vars.hpp"
#include "utils/logger.hpp"
#include "utils/utils.hpp"

namespace ncclsee::p2p {
inline ncclResult_t event_stop(void *eHandle) {
    const auto *eDescr =
        reinterpret_cast<ncclProfilerEventDescr_v2_t *>(eHandle);

    logger::debug("NCCLSEE Profiler event stop for P2P (name: {}, peer: {})",
                  eDescr->p2p.name, eDescr->p2p.peer);

    return ncclSuccess;
}
} // namespace ncclsee::p2p

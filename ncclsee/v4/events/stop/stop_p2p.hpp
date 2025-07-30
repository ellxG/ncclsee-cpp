#pragma once

#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

namespace ncclsee::v4::p2p {
inline ncclResult_t event_stop(void *eHandle) {
    const auto *eDescr =
        reinterpret_cast<ncclProfilerEventDescr_v4_t *>(eHandle);

    logger::debug(
        "NCCLSEE Profiler event stop for P2P (function: {}, peer: {})",
        eDescr->p2p.func, eDescr->p2p.peer);

    return ncclSuccess;
}
} // namespace ncclsee::v4::p2p

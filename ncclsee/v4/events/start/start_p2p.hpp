#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

namespace ncclsee::v4::p2p {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::trace(
        "NCCLSEE Profiler P2P event started from rank {}: {} ({} x {})",
        eDescr->rank, eDescr->p2p.func, eDescr->p2p.count,
        eDescr->p2p.datatype);

    return ncclSuccess;
}
} // namespace ncclsee::v4::p2p
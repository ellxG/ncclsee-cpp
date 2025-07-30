#pragma once

#include <nccl/profiler.h>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::p2p {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("Event start for P2P operation");

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("Event start called with null context");
        return ncclInvalidUsage;
    }

    ctx->p2p.emplace_back(); // Add a new P2P event to the pool
    auto &p2p_event = ctx->p2p.back();
    static_cast<ncclProfilerEventDescr_v4_t &>(p2p_event) = *eDescr;

    p2p_event.idx = ctx->p2p.size() - 1; // Set the index of the event
    p2p_event.ctx = ctx;
    p2p_event.start = time_point_t::clock::now();

    *eHandle = &p2p_event;

    logger::debug("P2P event started from rank {}: {} ({} x {})", eDescr->rank,
                  eDescr->p2p.func, eDescr->p2p.count, eDescr->p2p.datatype);

    return ncclSuccess;
}
} // namespace ncclsee::v4::p2p
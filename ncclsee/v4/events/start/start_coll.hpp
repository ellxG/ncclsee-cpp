#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::collectives {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    if (eDescr->type != ncclProfileColl) {
        logger::error(
            "NCCLSEE Profiler event start called with non-collective type");
        return ncclInvalidUsage;
    }

    if (eDescr->coll.func == nullptr) {
        logger::warn("NCCLSEE Profiler event start called with null collective "
                     "function");
    } else {
        logger::debug(
            "NCCLSEE Profiler event start for collective (function: {})",
            eDescr->coll.func);
    }

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("NCCLSEE Profiler event start called with null context");
        return ncclInvalidUsage;
    }

    ctx->coll.emplace_back(); // Add a new Collective event to the pool
    auto &coll_event = ctx->coll.back();
    static_cast<ncclProfilerEventDescr_v4_t &>(coll_event) = *eDescr;

    coll_event.idx = ctx->coll.size() - 1; // Set the index of the event
    coll_event.ctx = ctx;
    coll_event.start = time_point_t::clock::now();

    *eHandle = &coll_event;

    logger::trace(
        "NCCLSEE Profiler collective event started from rank {}: {} ({} x {})",
        coll_event.rank, coll_event.coll.func, coll_event.coll.count,
        coll_event.coll.datatype);

    return ncclSuccess;
}
} // namespace ncclsee::v4::collectives
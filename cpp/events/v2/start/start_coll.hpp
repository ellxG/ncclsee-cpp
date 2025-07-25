#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "utils/env_vars.hpp"
#include "utils/utils.hpp"

#include "events/v2/context.hpp"
#include "events/v2/event.hpp"

namespace ncclsee::collectives {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v2_t *eDescr) {
    if (eDescr->type != ncclProfileColl) {
        logger::error(
            "NCCLSEE Profiler event start called with non-collective type");
        return ncclInvalidUsage;
    }

    if (eDescr->coll.name == nullptr) {
        logger::warn(
            "NCCLSEE Profiler event start called with null collective name");
    } else {
        logger::debug("NCCLSEE Profiler event start for collective (name: {})",
                      eDescr->coll.name);
    }

    auto *ctx = static_cast<ncclsee::Context *>(context);
    if (!ctx) {
        logger::error("NCCLSEE Profiler event start called with null context");
        return ncclInvalidUsage;
    }

    const auto idx = ctx->coll_idx.fetch_add(1);
    if (idx >= ncclsee::POOL_SIZE) {
        logger::error("NCCLSEE Profiler group event pool overflow");
        return ncclSystemError;
    }

    auto &coll_event = ctx->coll[idx];

    static_cast<ncclProfilerEventDescr_v2_t &>(coll_event) = *eDescr;

    coll_event.idx = idx; // Set the index of the event
    coll_event.ctx = ctx;
    coll_event.start = time_point_t::clock::now();

    *eHandle = &coll_event;

    logger::trace("NCCLSEE Profiler collective event started at index {}", idx);
    logger::trace("NCCLSEE Profiler collective event details: {}", coll_event.type);
    logger::trace("NCCLSEE Profiler collective event start time: {}",
                  coll_event.start.time_since_epoch().count());

    return ncclSuccess;
}
} // namespace ncclsee::collectives
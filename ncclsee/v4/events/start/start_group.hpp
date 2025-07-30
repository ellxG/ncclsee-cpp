#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::group {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("NCCLSEE Profiler event start for group");

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("NCCLSEE Profiler event start called with null context");
        return ncclInvalidUsage;
    }

    ctx->groups.emplace_back(); // Add a new Group event to the pool

    auto &group_event = ctx->groups.back();

    static_cast<ncclProfilerEventDescr_v4_t &>(group_event) = *eDescr;

    group_event.idx = ctx->groups.size() - 1; // Set the index of the event
    group_event.ctx = ctx;
    group_event.start = time_point_t::clock::now();

    *eHandle = &group_event;

    logger::trace("NCCLSEE Profiler group event started from rank {}",
                  group_event.rank);

    return ncclSuccess;
}
} // namespace ncclsee::v4::group
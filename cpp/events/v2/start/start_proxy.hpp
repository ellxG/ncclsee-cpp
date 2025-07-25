#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "utils/env_vars.hpp"
#include "utils/utils.hpp"
#include "utils/logger.hpp"

#include "events/structs/context.hpp"
#include "events/structs/group.hpp"

namespace ncclsee::group {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v2_t *eDescr) {
    logger::debug("NCCLSEE Profiler event start for group");

    auto *ctx = static_cast<ncclsee::Context *>(context);
    if (!ctx) {
        logger::error("NCCLSEE Profiler event start called with null context");
        return ncclInvalidUsage;
    }

    const auto idx = ctx->groups_idx.fetch_add(1);
    if (idx >= ncclsee::POOL_SIZE) {
        logger::error("NCCLSEE Profiler group event pool overflow");
        return ncclSystemError;
    }

    ctx->groups[idx] = {eDescr->type, eDescr->name, eDescr->id};
    auto &group_event = ctx->groups[idx];

    group_event.count = idx;
    group_event.op_type = eDescr->type;
    group_event.ctx = ctx;
    group_event.start = std::chrono::system_clock::now();

    *eHandle = &ctx->groups[idx];

    logger::trace("NCCLSEE Profiler group event started at index {}", idx);
    logger::trace("NCCLSEE Profiler group event details: {}", group_event.op_type);
    logger::trace("NCCLSEE Profiler group event start time: {}", group_event.start.time_since_epoch().count());

    return ncclSuccess;
}
} // namespace ncclsee::group
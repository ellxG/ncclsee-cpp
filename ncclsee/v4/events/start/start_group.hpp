#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::group {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("Event start for group");

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("Event start called with null context");
        return ncclInvalidUsage;
    }

    const auto [idx, it, success] = ctx->groups.emplace(*eDescr);
    if (!success) {
        logger::error("Event start failed to emplace group");
        return ncclInternalError;
    }
    auto &group_event = it->second;

    group_event.idx = idx;
    group_event.ctx = ctx;
    group_event.parentObj = eDescr->parentObj;

    group_event.start = time_point_t::clock::now();

    *eHandle = &group_event;

    logger::debug("Event group started (rank: {}, idx: {}).",
                  group_event.rank, group_event.idx);

    return ncclSuccess;
}
} // namespace ncclsee::v4::group
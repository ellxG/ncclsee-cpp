#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::collectives {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("Event start for collective (function: {})",
                  eDescr->coll.func);

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("Event start called with null context");
        return ncclInvalidUsage;
    }

    const auto [idx, it, success] = ctx->coll.emplace(*eDescr);
    if (!success) {
        logger::error("Event start failed to emplace collective");
        return ncclInternalError;
    }
    auto &coll_event = it->second;

    coll_event.idx = idx;
    coll_event.ctx = ctx;
    coll_event.parentObj = eDescr->parentObj;

    auto *parent = reinterpret_cast<Group *>(coll_event.parentObj);
    parent->children.insert(&coll_event);

    coll_event.start = time_point_t::clock::now();

    *eHandle = &coll_event;

    logger::debug("Event collective started (rank: {}, idx: {}, func: {}, "
                  "count: {}, datatype: {})",
                  coll_event.rank, coll_event.idx, coll_event.coll.func,
                  coll_event.coll.count, coll_event.coll.datatype);

    parent->report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::collectives
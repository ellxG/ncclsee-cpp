#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/utils.hpp"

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

    const auto [idx, it, success] = ctx->p2p.emplace(*eDescr);
    if (!success) {
        logger::error("Event start failed to emplace P2P");
        return ncclInternalError;
    }
    auto &p2p_event = it->second;

    p2p_event.idx = idx;
    p2p_event.ctx = ctx;
    p2p_event.parentObj = eDescr->parentObj;

    auto *parent = reinterpret_cast<Group *>(p2p_event.parentObj);
    parent->children.insert(&p2p_event);

    p2p_event.start = time_point_t::clock::now();

    *eHandle = &p2p_event;

    logger::debug("Event P2P started (rank: {}, idx: {}, func: {}, count: {}, "
                  "datatype: {})",
                  p2p_event.rank, p2p_event.idx, p2p_event.p2p.func,
                  p2p_event.p2p.count, p2p_event.p2p.datatype);

    parent->report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::p2p
#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::kernel {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("Event start for kernel");

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("Event start called with null context");
        return ncclInvalidUsage;
    }

    const auto [idx, it, success] = ctx->kernel_ch.emplace(*eDescr);
    if (!success) {
        logger::error("Event start failed to emplace kernel");
        return ncclInternalError;
    }
    auto &kernel_event = it->second;

    kernel_event.idx = idx;
    kernel_event.ctx = ctx;
    kernel_event.parentObj = eDescr->parentObj;
    kernel_event.ptimer_start = eDescr->kernelCh.pTimer;

    auto *parent = reinterpret_cast<EventBase *>(kernel_event.parentObj);
    switch (parent->type) {
    case ncclProfileColl: {
        auto *coll_parent = reinterpret_cast<Collective *>(parent);
        coll_parent->children.insert(&kernel_event);
        break;
    }
    case ncclProfileP2p: {
        auto *p2p_parent = reinterpret_cast<P2P *>(parent);
        p2p_parent->children.insert(&kernel_event);
        break;
    }
    default:
        logger::error(
            "Event kernel start called with unknown parent object type");
        break;
    }

    if (kernel_event.parentObj == nullptr) {
        logger::error("Event kernel start called with null parent object");
    }

    kernel_event.start = std::chrono::system_clock::now();

    *eHandle = &kernel_event;

    logger::debug("Event kernel started (rank: {}, idx: {}, channel ID: {}).",
                  kernel_event.rank, kernel_event.idx,
                  kernel_event.kernelCh.channelId);

    parent->report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel
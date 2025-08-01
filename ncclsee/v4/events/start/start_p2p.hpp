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

    const auto &event =
        Context::add_event_to_pool(ctx->p2p, ctx, eHandle, eDescr);

    logger::debug("Event P2P started (rank: {}, idx: {}, func: {}, count: {}, "
                  "datatype: {})",
                  event.rank, event.idx, event.p2p.func, event.p2p.count,
                  event.p2p.datatype);

    event.report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::p2p
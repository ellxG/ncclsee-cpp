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

    auto &event =
        Context::add_event_to_pool(ctx->kernel_ch, ctx, eHandle, eDescr);

    event.ptimer_start = eDescr->kernelCh.pTimer;

    logger::debug("Event kernel started (rank: {}, idx: {}, channel ID: {}).",
                  event.rank, event.idx, event.kernelCh.channelId);

    event.report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel
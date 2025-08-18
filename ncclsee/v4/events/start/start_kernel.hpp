#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::kernel {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("Event start for kernel");

    auto *ctx = static_cast<Context *>(context);
    if (!ctx) {
        logger::error("Event start called with null context");
        return ncclInvalidUsage;
    }

    auto &event = Context::create_event<KernelCh>(ctx, eHandle, eDescr);

    logger::debug(
        "Event kernel started (rank: {}, op. id: {}, channel ID: {}).",
        event.rank, event.operation_id, event.kernelCh.channelId);

    event.report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel
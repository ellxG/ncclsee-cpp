#pragma once

#include <nccl/profiler.h>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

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

    ctx->kernel_ch.emplace_back(); // Add a new kernel event to the pool

    auto &kernel_event = ctx->kernel_ch.back();
    static_cast<ncclProfilerEventDescr_v4_t &>(kernel_event) = *eDescr;

    kernel_event.idx = ctx->kernel_ch.size() - 1;
    kernel_event.ctx = ctx;
    kernel_event.parentObj = eDescr->parentObj;

    if (kernel_event.parentObj == nullptr) {
        logger::error("Event kernel start called with null parent object");
    }

    kernel_event.start = std::chrono::system_clock::now();

    *eHandle = &kernel_event;

    logger::debug("Event kernel started (rank: {}, idx: {}, channel ID: {}).",
                  kernel_event.rank, kernel_event.idx,
                  kernel_event.kernelCh.channelId);

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel
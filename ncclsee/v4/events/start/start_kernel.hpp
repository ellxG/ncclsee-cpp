#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"

namespace ncclsee::v4::kernel {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("NCCLSEE Profiler event start for kernel");

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("NCCLSEE Profiler event start called with null context");
        return ncclInvalidUsage;
    }

    ctx->kernels.emplace_back(); // Add a new kernel event to the pool

    auto &kernel_event = ctx->kernels.back();
    static_cast<ncclProfilerEventDescr_v4_t &>(kernel_event) = *eDescr;

    kernel_event.count = ctx->kernels.size() - 1;
    kernel_event.op_type = eDescr->type;
    kernel_event.ctx = ctx;
    kernel_event.start = std::chrono::system_clock::now();

    *eHandle = &kernel_event;

    logger::trace("NCCLSEE Profiler kernel event started from rank {}: channel ID {}",
                  kernel_event.rank, kernel_event.kernelCh.channelId);

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel
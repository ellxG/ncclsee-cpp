#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"

namespace ncclsee::v4::proxy {
inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("NCCLSEE Profiler event start for proxy");

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("NCCLSEE Profiler event start called with null context");
        return ncclInvalidUsage;
    }

    ctx->proxys.emplace_back(); // Add a new proxy event to the pool

    auto &proxy_event = ctx->proxys.back();

    proxy_event.count = ctx->proxys.size() - 1;
    proxy_event.op_type = eDescr->type;
    proxy_event.ctx = ctx;
    proxy_event.start = std::chrono::system_clock::now();

    *eHandle = &proxy_event;

    logger::trace("NCCLSEE Profiler proxy event started at index {}",
                  proxy_event.idx);
    logger::trace("NCCLSEE Profiler proxy event details: {}",
                  proxy_event.op_type);
    logger::trace("NCCLSEE Profiler proxy event start time: {}",
                  ncclsee::v4::utils::time_point_to_fmt(proxy_event.start));

    return ncclSuccess;
}
} // namespace ncclsee::v4::group
#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"

namespace ncclsee::v4::proxy {
namespace details {
inline ncclResult_t event_start_proxyOp(void *context, void **eHandle,
                                        ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("Event start for proxyOp operation");

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("Event start called with null context");
        return ncclInvalidUsage;
    }

    ctx->proxy_op.emplace_back(); // Add a new ProxyOp event to the pool
    auto &proxy_op_event = ctx->proxy_op.back();
    static_cast<ncclProfilerEventDescr_v4_t &>(proxy_op_event) = *eDescr;

    proxy_op_event.idx = ctx->proxy_op.size() - 1; // Set the index
    proxy_op_event.ctx = ctx;
    proxy_op_event.start = time_point_t::clock::now();

    *eHandle = &proxy_op_event;

    logger::debug("ProxyOp event started from rank {}: PID {}",
                  proxy_op_event.rank, proxy_op_event.proxyOp.pid);

    return ncclSuccess;
}

inline ncclResult_t event_start_proxyStep(void *context, void **eHandle,
                                          ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("Event start for proxyStep operation");

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("Event start called with null context");
        return ncclInvalidUsage;
    }

    ctx->proxy_step.emplace_back(); // Add a new ProxyStep event to the pool
    auto &proxy_step_event = ctx->proxy_step.back();
    static_cast<ncclProfilerEventDescr_v4_t &>(proxy_step_event) = *eDescr;

    proxy_step_event.idx = ctx->proxy_step.size() - 1; // Set the index
    proxy_step_event.ctx = ctx;
    proxy_step_event.start = time_point_t::clock::now();

    *eHandle = &proxy_step_event;

    logger::debug("ProxyStep event started from rank {}: Step {}",
                  proxy_step_event.rank, proxy_step_event.proxyStep.step);

    return ncclSuccess;
}

inline ncclResult_t event_start_proxyCtrl(void *context, void **eHandle,
                                          ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("Event start for proxyCtrl operation");

    auto *ctx = static_cast<ncclsee::v4::Context *>(context);
    if (!ctx) {
        logger::error("Event start called with null context");
        return ncclInvalidUsage;
    }

    ctx->proxy_ctrl.emplace_back(); // Add a new ProxyCtrl event to the pool
    auto &proxy_ctrl_event = ctx->proxy_ctrl.back();
    static_cast<ncclProfilerEventDescr_v4_t &>(proxy_ctrl_event) = *eDescr;

    proxy_ctrl_event.idx = ctx->proxy_ctrl.size() - 1; // Set the index
    proxy_ctrl_event.ctx = ctx;
    proxy_ctrl_event.start = time_point_t::clock::now();

    *eHandle = &proxy_ctrl_event;

    logger::debug("ProxyCtrl event started from rank {}");

    return ncclSuccess;
}

} // namespace details

inline ncclResult_t event_start(void *context, void **eHandle,
                                ncclProfilerEventDescr_v4_t *eDescr) {
    logger::debug("Event start for proxy");

    switch (eDescr->type) {
    case ncclProfileProxyOp:
        return details::event_start_proxyOp(context, eHandle, eDescr);
    case ncclProfileProxyStep:
        return details::event_start_proxyStep(context, eHandle, eDescr);
    case ncclProfileProxyCtrl:
        return details::event_start_proxyCtrl(context, eHandle, eDescr);
    default:
        logger::error("Event start called with unknown proxy type {}", eDescr->type);
        return ncclInvalidArgument; // Unsupported proxy type
    }
}

} // namespace ncclsee::v4::proxy
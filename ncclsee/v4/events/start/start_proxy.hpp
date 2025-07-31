#pragma once

#include <nccl/profiler.h>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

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

    ctx->proxy_op.emplace_back(*eDescr);
    auto &proxy_op_event = ctx->proxy_op.back();

    proxy_op_event.idx = ctx->proxy_op.size() - 1;
    proxy_op_event.ctx = ctx;
    proxy_op_event.parentObj = eDescr->parentObj;

    auto *parent = reinterpret_cast<Collective *>(proxy_op_event.parentObj);
    parent->children.insert(&proxy_op_event);

    proxy_op_event.start = time_point_t::clock::now();

    *eHandle = &proxy_op_event;

    logger::debug("Event proxyOp started (rank: {}, idx: {}, pid: {})",
                  proxy_op_event.rank, proxy_op_event.idx,
                  proxy_op_event.proxyOp.pid);

    parent->report_parent();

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

    ctx->proxy_step.emplace_back(*eDescr);
    auto &proxy_step_event = ctx->proxy_step.back();

    proxy_step_event.idx = ctx->proxy_step.size() - 1;
    proxy_step_event.ctx = ctx;
    proxy_step_event.parentObj = eDescr->parentObj;

    auto *parent = reinterpret_cast<ProxyOp *>(proxy_step_event.parentObj);
    parent->children.insert(&proxy_step_event);

    proxy_step_event.start = time_point_t::clock::now();

    *eHandle = &proxy_step_event;

    logger::debug("Event proxyStep started (rank: {}, idx: {}, step: {})",
                  proxy_step_event.rank, proxy_step_event.idx,
                  proxy_step_event.proxyStep.step);

    parent->report_parent();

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

    ctx->proxy_ctrl.emplace_back(*eDescr);
    auto &proxy_ctrl_event = ctx->proxy_ctrl.back();

    proxy_ctrl_event.idx = ctx->proxy_ctrl.size() - 1;
    proxy_ctrl_event.ctx = ctx;

    proxy_ctrl_event.start = time_point_t::clock::now();

    *eHandle = &proxy_ctrl_event;

    logger::debug("Event proxyCtrl started (rank: {}, idx: {}).",
                  proxy_ctrl_event.rank, proxy_ctrl_event.idx);

    proxy_ctrl_event.parentObj = eDescr->parentObj;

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
        logger::error("Event start called with unknown proxy type {}",
                      eDescr->type);
        return ncclInvalidArgument; // Unsupported proxy type
    }
}

} // namespace ncclsee::v4::proxy
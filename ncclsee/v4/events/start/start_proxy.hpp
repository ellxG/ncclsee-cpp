#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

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

    const auto &event =
        Context::add_event_to_pool(ctx->proxy_op, ctx, eHandle, eDescr);

    logger::debug("Event proxyOp started (rank: {}, op. id: {}, pid: {})",
                  event.rank, event.operation_id, event.proxyOp.pid);

    event.report_parent();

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

    const auto &event =
        Context::add_event_to_pool(ctx->proxy_step, ctx, eHandle, eDescr);

    logger::debug("Event proxyStep started (rank: {}, op. id: {}, step: {})",
                  event.rank, event.operation_id, event.proxyStep.step);

    event.report_parent();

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

    const auto &event =
        Context::add_event_to_pool(ctx->proxy_ctrl, ctx, eHandle, eDescr);

    logger::debug("Event proxyCtrl started (rank: {}, op. id: {}).", event.rank,
                  event.operation_id);

    event.report_parent();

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
#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "../../context.hpp"
#include "ncclsee/core/event_types/p2p/p2p.hpp"

namespace ncclsee::core::proxy {
namespace details {
inline ncclResult_t event_start_proxyOp(void* context, void** eHandle,
                                        EventDescr_t* eDescr, watch_version::Stopwatch watch) {
  NCCLSEE_LOG_DEBUG("Event start for proxyOp operation");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->proxyOpFactory.createEvent(eHandle, eDescr, watch);

  NCCLSEE_LOG_DEBUG("Event proxyOp started (rank: {}, op. id: {}, pid: {})", event.rank,
                event.global_id, event.proxyOp.pid);

  event.report_parent();

  return ncclSuccess;
}

inline ncclResult_t event_start_proxyStep(void* context, void** eHandle,
                                          EventDescr_t* eDescr, watch_version::Stopwatch watch) {
  NCCLSEE_LOG_DEBUG("Event start for proxyStep operation");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->proxyStepFactory.createEvent(eHandle, eDescr, watch);

  NCCLSEE_LOG_DEBUG("Event proxyStep started (rank: {}, op. id: {}, step: {})", event.rank,
                event.global_id, event.proxyStep.step);

  event.report_parent();

  return ncclSuccess;
}

inline ncclResult_t event_start_proxyCtrl(void* context, void** eHandle,
                                          EventDescr_t* eDescr, watch_version::Stopwatch watch) {
  NCCLSEE_LOG_DEBUG("Event start for proxyCtrl operation");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->proxyStepFactory.createEvent(eHandle, eDescr, watch);

  NCCLSEE_LOG_DEBUG("Event proxyCtrl started (rank: {}, op. id: {}).", event.rank, event.global_id);

  event.report_parent();

  return ncclSuccess;
}

} // namespace details

inline ncclResult_t event_start(void* context, void** eHandle,
                                EventDescr_t* eDescr, watch_version::Stopwatch watch) {
  NCCLSEE_LOG_DEBUG("Event start for proxy");

  switch (eDescr->type) {
    case ncclProfileProxyOp:
      return details::event_start_proxyOp(context, eHandle, eDescr, watch);
    case ncclProfileProxyStep:
      return details::event_start_proxyStep(context, eHandle, eDescr, watch);
    case ncclProfileProxyCtrl:
      return details::event_start_proxyCtrl(context, eHandle, eDescr, watch);
    default:
      NCCLSEE_LOG_ERROR("Event start called with unknown proxy type {}", eDescr->type);
      return ncclInvalidArgument; // Unsupported proxy type
  }
}

} // namespace ncclsee::core::proxy
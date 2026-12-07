#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/core/context.hpp"


namespace ncclsee::core::proxy {
namespace details {
inline ncclResult_t event_start_proxyOp(void* context, void** eHandle,
                                        EventDescr_t* eDescr, uint64_t start_time) {
  NCCLSEE_LOG_DEBUG("Event start for proxyOp operation");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto* event = ctx->proxyOpFactory.createEvent(eHandle, eDescr, start_time);

  if (!event) {
    return ncclSuccess;
  }

  NCCLSEE_LOG_DEBUG("Event ProxyOp started (rank: {}, op. id: {}, channel ID: {}).", event->rank,
                event->global_id, event->kernelCh.channelId);

  event->report_parent();

  return ncclSuccess;
}

inline ncclResult_t event_start_proxyStep(void* context, void** eHandle,
                                          EventDescr_t* eDescr, uint64_t start_time) {
  NCCLSEE_LOG_DEBUG("Event start for proxyStep operation");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto* event = ctx->proxyStepFactory.createEvent(eHandle, eDescr, start_time);

  if (!event) {
    return ncclSuccess;
  }

  NCCLSEE_LOG_DEBUG("Event kernel started (rank: {}, op. id: {}, channel ID: {}).", event->rank,
                event->global_id, event->kernelCh.channelId);

  event->report_parent();

  return ncclSuccess;
}

inline ncclResult_t event_start_proxyCtrl(void* context, void** eHandle,
                                          EventDescr_t* eDescr, uint64_t start_time) {
  NCCLSEE_LOG_DEBUG("Event start for proxyCtrl operation");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->proxyCtrlFactory.createEvent(eHandle, eDescr, start_time);

  NCCLSEE_LOG_DEBUG("Event proxyCtrl started (rank: {}, op. id: {}).", event.rank, event.global_id);

  event.report_parent();

  return ncclSuccess;
}

} // namespace details

inline ncclResult_t event_start(void* context, void** eHandle,
                                EventDescr_t* eDescr, uint64_t start_time) {
  NCCLSEE_LOG_DEBUG("Event start for proxy");

  switch (eDescr->type) {
    case ncclProfileProxyOp:
      return details::event_start_proxyOp(context, eHandle, eDescr, start_time);
    case ncclProfileProxyStep:
      return details::event_start_proxyStep(context, eHandle, eDescr, start_time);
    case ncclProfileProxyCtrl:
      return details::event_start_proxyCtrl(context, eHandle, eDescr, start_time);
    default:
      NCCLSEE_LOG_ERROR("Event start called with unknown proxy type {}", eDescr->type);
      return ncclInvalidArgument; // Unsupported proxy type
  }
}

} // namespace ncclsee::core::proxy
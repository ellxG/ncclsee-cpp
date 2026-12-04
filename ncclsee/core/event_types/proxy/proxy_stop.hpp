#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/proxy/proxy_ctrl.hpp"
#include "ncclsee/core/event_types/proxy/proxy_op.hpp"
#include "ncclsee/core/event_types/proxy/proxy_step.hpp"

namespace ncclsee::core::proxy {

namespace details {
inline ncclResult_t event_stop_proxyOp(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for proxyOp operation");

  auto* event = static_cast<ProxyOp*>(eHandle);

  event->watch.set_stop(); // Set the stop time

  NCCLSEE_LOG_DEBUG("Event proxyOp stopped (rank: {}, op. id: {}, pid: {}, children: {}). "
                "Duration: {} seconds",
                event->rank, event->global_id, event->proxyOp.pid, event->children.size(),
                event->duration());

  event->report_parent();

  return ncclSuccess;
}

inline ncclResult_t event_stop_proxyStep(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for proxyStep operation");

  auto* event = static_cast<ProxyStep*>(eHandle);

  event->watch.set_stop(); // Set the stop time

  NCCLSEE_LOG_DEBUG("Event proxyStep stopped (rank: {}, op. id: {}, step: {}, "
                "children: {}). "
                "Duration: {} seconds",
                event->rank, event->global_id, event->proxyStep.step, event->children.size(),
                event->duration());

  event->report_parent();

  return ncclSuccess;
}

inline ncclResult_t event_stop_proxyCtrl(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for proxyCtrl operation");

  auto* event = static_cast<ProxyCtrl*>(eHandle);

  event->watch.set_stop(); // Set the stop time

  NCCLSEE_LOG_DEBUG("Event proxyCtrl stopped (rank: {}, op. id: {}). Duration: {} seconds", event->rank,
                event->global_id, event->duration());

  return ncclSuccess;
}

} // namespace details

inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for proxy");

  auto* event = static_cast<EventBase*>(eHandle);

  switch (event->type) {
    case ncclProfileProxyOp:
      return details::event_stop_proxyOp(eHandle);
    case ncclProfileProxyStep:
      return details::event_stop_proxyStep(eHandle);
    case ncclProfileProxyCtrl:
      return details::event_stop_proxyCtrl(eHandle);
    default:
      NCCLSEE_LOG_ERROR("Event stop called with unknown proxy type");
      return ncclInvalidArgument; // Unsupported proxy type
  }
}
} // namespace ncclsee::core::proxy

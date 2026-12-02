#pragma once

#include "ncclsee/core/version.hpp"

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/core/event_types/base/event_base.hpp"

namespace ncclsee::core::proxy {
namespace details {
inline ncclResult_t event_record_proxyOp(void* eHandle, const ncclProfilerEventState_t eState,
                                         const EventStateArgs_t* eStateArgs) {
  NCCLSEE_LOG_DEBUG("Event record for proxyOp with state {}", static_cast<int>(eState));

  auto* event = static_cast<EventBase*>(eHandle);

  switch (eState) {
    case ncclProfilerProxyOpInProgress_v4:
      NCCLSEE_LOG_DEBUG("Recording proxyOp in progress for event op. id: {}", event->global_id);
      break;
    default:
      NCCLSEE_LOG_WARN("Event record called with unknown proxyOp state: {}", static_cast<int>(eState));
      break;
  }

  return ncclSuccess;
}

inline ncclResult_t event_record_proxyStep(void* eHandle, const ncclProfilerEventState_t eState,
                                           EventStateArgs_t* eStateArgs) {
  NCCLSEE_LOG_DEBUG("Event record for proxyStep with state {}", static_cast<int>(eState));

  auto* event = static_cast<EventBase*>(eHandle);

  switch (eState) {
    case ncclProfilerProxyStepSendGPUWait:
      NCCLSEE_LOG_DEBUG("ProxyStep: Waiting for send data from GPU for op. id: {}",
                    event->global_id);
      break;
    case ncclProfilerProxyStepSendPeerWait_v4:
      NCCLSEE_LOG_DEBUG("ProxyStep: Waiting for recv clear to send credits for "
                    "op. id: {}",
                    event->global_id);
      break;
    case ncclProfilerProxyStepSendWait:
      NCCLSEE_LOG_DEBUG("ProxyStep: Waiting for send data from network for op. id: {}",
                    event->global_id);
      break;
    case ncclProfilerProxyStepRecvWait:
      NCCLSEE_LOG_DEBUG("ProxyStep: Waiting for recv data from network for op. id: {}",
                    event->global_id);
      break;
    case ncclProfilerProxyStepRecvFlushWait:
      NCCLSEE_LOG_DEBUG("ProxyStep: Waiting for recv data flush to GPU for op. id: {}",
                    event->global_id);
      break;
    case ncclProfilerProxyStepRecvGPUWait:
      NCCLSEE_LOG_DEBUG("ProxyStep: Waiting for recv data consumption from GPU "
                    "for op. id: {}",
                    event->global_id);
      break;
    default:
      NCCLSEE_LOG_WARN("Event record called with unknown proxyStep state: {}",
                   static_cast<int>(eState));
      break;
  }

  NCCLSEE_LOG_DEBUG("ProxyStep event recorded (rank:{}, idx: {}, transSize: {}).", event->rank,
                event->global_id, eStateArgs->proxyStep.transSize);

  return ncclSuccess;
}

inline ncclResult_t event_record_proxyCtrl(void* eHandle, const ncclProfilerEventState_t eState,
                                           EventStateArgs_t* eStateArgs) {
  NCCLSEE_LOG_DEBUG("Event record for proxyCtrl with state {}", static_cast<int>(eState));

  auto* event = static_cast<EventBase*>(eHandle);

  switch (eState) {
    case ncclProfilerProxyCtrlIdle:
      NCCLSEE_LOG_DEBUG("ProxyCtrl: Progress thread idle for op. id: {}", event->global_id);
      break;
    case ncclProfilerProxyCtrlActive:
      NCCLSEE_LOG_DEBUG("ProxyCtrl: Progress thread active for op. id: {}", event->global_id);
      break;
    case ncclProfilerProxyCtrlSleep:
      NCCLSEE_LOG_DEBUG("ProxyCtrl: Progress thread sleeping for op. id: {}", event->global_id);
      break;
    case ncclProfilerProxyCtrlWakeup:
      NCCLSEE_LOG_DEBUG("ProxyCtrl: Progress thread waking up for op. id: {}", event->global_id);
      break;
    case ncclProfilerProxyCtrlAppend:
      NCCLSEE_LOG_DEBUG("ProxyCtrl: Append new network work item begin for op. id: {}",
                    event->global_id);
      break;
    case ncclProfilerProxyCtrlAppendEnd:
      NCCLSEE_LOG_DEBUG("ProxyCtrl: Append new network work item end for op. id: {}",
                    event->global_id);
      break;
    default:
      NCCLSEE_LOG_WARN("Event record called with unknown proxyCtrl state: {}",
                   static_cast<int>(eState));
      break;
  }

  NCCLSEE_LOG_DEBUG("ProxyCtrl event recorded (rank:{}, idx: {}, appendedProxyOps: {}).", event->rank,
                event->global_id, eStateArgs->proxyCtrl.appendedProxyOps);

  return ncclSuccess;
}

} // namespace details

inline ncclResult_t event_record(void* eHandle, const ncclProfilerEventState_t eState,
                                 EventStateArgs_t* eStateArgs) {
  NCCLSEE_LOG_DEBUG("Event record for proxy with state {}", static_cast<int>(eState));

  auto* event = static_cast<EventBase*>(eHandle);

  switch (event->type) {
    case ncclProfileProxyOp:
      return details::event_record_proxyOp(eHandle, eState, eStateArgs);
    case ncclProfileProxyStep:
      return details::event_record_proxyStep(eHandle, eState, eStateArgs);
    case ncclProfileProxyCtrl:
      return details::event_record_proxyCtrl(eHandle, eState, eStateArgs);
    default:
      NCCLSEE_LOG_ERROR("Event record called with unknown proxy type: {}", event->type);
      return ncclInvalidArgument; // Unsupported proxy type
  }
}

} // namespace ncclsee::core::proxy

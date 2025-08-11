#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::proxy {
namespace details {
inline ncclResult_t
event_record_proxyOp(void *eHandle, const ncclProfilerEventState_v4_t eState,
                     const ncclProfilerEventStateArgs_v4_t *eStateArgs) {
    logger::debug("Event record for proxyOp with state {}",
                  static_cast<int>(eState));

    auto *event = static_cast<EventBase *>(eHandle);

    switch (eState) {
    case ncclProfilerProxyOpInProgress_v4:
        logger::debug("Recording proxyOp in progress for event op. id: {}",
                      event->operation_id);
        break;
    default:
        logger::warn("Event record called with unknown proxyOp state: {}",
                     static_cast<int>(eState));
        break;
    }

    return ncclSuccess;
}

inline ncclResult_t
event_record_proxyStep(void *eHandle, const ncclProfilerEventState_v4_t eState,
                       ncclProfilerEventStateArgs_v4_t *eStateArgs) {
    logger::debug("Event record for proxyStep with state {}",
                  static_cast<int>(eState));

    auto *event = static_cast<EventBase *>(eHandle);

    switch (eState) {
    case ncclProfilerProxyStepSendGPUWait:
        logger::debug(
            "ProxyStep: Waiting for send data from GPU for op. id: {}",
            event->operation_id);
        break;
    case ncclProfilerProxyStepSendPeerWait_v4:
        logger::debug("ProxyStep: Waiting for recv clear to send credits for "
                      "op. id: {}",
                      event->operation_id);
        break;
    case ncclProfilerProxyStepSendWait:
        logger::debug(
            "ProxyStep: Waiting for send data from network for op. id: {}",
            event->operation_id);
        break;
    case ncclProfilerProxyStepRecvWait:
        logger::debug(
            "ProxyStep: Waiting for recv data from network for op. id: {}",
            event->operation_id);
        break;
    case ncclProfilerProxyStepRecvFlushWait:
        logger::debug(
            "ProxyStep: Waiting for recv data flush to GPU for op. id: {}",
            event->operation_id);
        break;
    case ncclProfilerProxyStepRecvGPUWait:
        logger::debug("ProxyStep: Waiting for recv data consumption from GPU "
                      "for op. id: {}",
                      event->operation_id);
        break;
    default:
        logger::warn("Event record called with unknown proxyStep state: {}",
                     static_cast<int>(eState));
        break;
    }

    logger::debug("ProxyStep event recorded (rank:{}, idx: {}, transSize: {}).",
                  event->rank, event->operation_id,
                  eStateArgs->proxyStep.transSize);

    return ncclSuccess;
}

inline ncclResult_t
event_record_proxyCtrl(void *eHandle, const ncclProfilerEventState_v4_t eState,
                       ncclProfilerEventStateArgs_v4_t *eStateArgs) {
    logger::debug("Event record for proxyCtrl with state {}",
                  static_cast<int>(eState));

    auto *event = static_cast<EventBase *>(eHandle);

    switch (eState) {
    case ncclProfilerProxyCtrlIdle:
        logger::debug("ProxyCtrl: Progress thread idle for op. id: {}",
                      event->operation_id);
        break;
    case ncclProfilerProxyCtrlActive:
        logger::debug("ProxyCtrl: Progress thread active for op. id: {}",
                      event->operation_id);
        break;
    case ncclProfilerProxyCtrlSleep:
        logger::debug("ProxyCtrl: Progress thread sleeping for op. id: {}",
                      event->operation_id);
        break;
    case ncclProfilerProxyCtrlWakeup:
        logger::debug("ProxyCtrl: Progress thread waking up for op. id: {}",
                      event->operation_id);
        break;
    case ncclProfilerProxyCtrlAppend:
        logger::debug(
            "ProxyCtrl: Append new network work item begin for op. id: {}",
            event->operation_id);
        break;
    case ncclProfilerProxyCtrlAppendEnd:
        logger::debug(
            "ProxyCtrl: Append new network work item end for op. id: {}",
            event->operation_id);
        break;
    default:
        logger::warn("Event record called with unknown proxyCtrl state: {}",
                     static_cast<int>(eState));
        break;
    }

    logger::debug(
        "ProxyCtrl event recorded (rank:{}, idx: {}, appendedProxyOps: {}).",
        event->rank, event->operation_id,
        eStateArgs->proxyCtrl.appendedProxyOps);

    return ncclSuccess;
}

} // namespace details

inline ncclResult_t event_record(void *eHandle,
                                 const ncclProfilerEventState_v4_t eState,
                                 ncclProfilerEventStateArgs_v4_t *eStateArgs) {
    logger::debug("Event record for proxy with state {}",
                  static_cast<int>(eState));

    auto *event = static_cast<EventBase *>(eHandle);

    switch (event->type) {
    case ncclProfileProxyOp:
        return details::event_record_proxyOp(eHandle, eState, eStateArgs);
    case ncclProfileProxyStep:
        return details::event_record_proxyStep(eHandle, eState, eStateArgs);
    case ncclProfileProxyCtrl:
        return details::event_record_proxyCtrl(eHandle, eState, eStateArgs);
    default:
        logger::error("Event record called with unknown proxy type: {}",
                      event->type);
        return ncclInvalidArgument; // Unsupported proxy type
    }
}

} // namespace ncclsee::v4::proxy

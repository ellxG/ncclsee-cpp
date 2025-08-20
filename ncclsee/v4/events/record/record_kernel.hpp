#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::kernel {
inline ncclResult_t
event_record(void *eHandle, const ncclProfilerEventState_v4_t eState,
             const ncclProfilerEventStateArgs_v4_t *eStateArgs) {
    logger::debug("Event record for kernel with state {}",
                  static_cast<int>(eState));

    auto *event = static_cast<EventBase *>(eHandle);

    switch (eState) {
    case ncclProfilerKernelChStop: {
        logger::debug("KernelCh: Stopping channel for op. id: {}",
                      event->operation_id);
        auto *kernel_event = dynamic_cast<KernelCh *>(event);
        kernel_event->ptimer_stop_raw = eStateArgs->kernelCh.pTimer;
        kernel_event->ptimer_stop =
            eStateArgs->kernelCh.pTimer + utils::gpu_clock_offset();
        break;
    }
    default:
        logger::warn("Event record called with unknown kernel state: {}",
                     static_cast<int>(eState));
        break;
    }

    logger::debug("Event kernelCh recorded (rank: {}, op. id: {}, channel ID: "
                  "{}). Duration: {} seconds",
                  event->rank, event->operation_id, event->kernelCh.channelId,
                  event->duration());

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel

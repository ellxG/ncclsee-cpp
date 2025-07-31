#pragma once

#include <nccl/profiler.h>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::kernel {
inline ncclResult_t event_record(void *eHandle,
                                 ncclProfilerEventState_v4_t eState,
                                 ncclProfilerEventStateArgs_v4_t *eStateArgs) {
    logger::debug("Event record for kernel with state {}", int(eState));

    auto *event = static_cast<EventBase *>(eHandle);

    switch (eState) {
    case ncclProfilerKernelChStop: {
        logger::debug("KernelCh: Stopping channel for event idx: {}",
                      event->idx);
        auto *kernel_event = static_cast<KernelCh *>(event);
        kernel_event->ptimer_stop = eStateArgs->kernelCh.pTimer;
        break;
    }
    default:
        logger::warn("Event record called with unknown kernel state: {}",
                     int(eState));
        break;
    }

    logger::debug("Event kernelCh recorded (rank: {}, idx: {}, channel ID: "
                  "{}). Duration: {} seconds",
                  event->rank, event->idx, event->kernelCh.channelId,
                  event->duration());

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel

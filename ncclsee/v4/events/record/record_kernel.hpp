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
    case ncclProfilerKernelChStop:
        logger::debug("KernelCh: Stopping channel for event idx: {}",
                      event->idx);
        break;
    default:
        logger::warn("Event record called with unknown kernel state: {}",
                     int(eState));
        break;
    }

    event->stop = time_point_t::clock::now();

    const auto duration = utils::ptimers_to_secs(event->kernelCh.pTimer,
                                                 eStateArgs->kernelCh.pTimer);

    logger::debug("Event kernelCh recorded (rank: {}, idx: {}, pTimer: {}). "
                  "Duration: {} seconds",
                  event->rank, event->idx, eStateArgs->kernelCh.pTimer,
                  duration);

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel

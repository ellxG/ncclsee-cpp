#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/core/event_types/base/event_base.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch.hpp"


namespace ncclsee::core::kernel {
inline ncclResult_t event_record(void* eHandle, const ncclProfilerEventState_t eState,
                                 const EventStateArgs_t* eStateArgs) {
  NCCLSEE_LOG_DEBUG("Event record for kernel with state {}", static_cast<int>(eState));

  auto* event = static_cast<EventBase*>(eHandle);

  switch (eState) {
    case ncclProfilerKernelChStop: {
      NCCLSEE_LOG_DEBUG("KernelCh: Stopping channel for op. id: {}", event->global_id);
      auto* kernel_event = static_cast<KernelCh*>(event); // static_cast is safe here (logic)
      kernel_event->ptimer_stop = eStateArgs->kernelCh.pTimer;
      break;
    }
    default:
      NCCLSEE_LOG_WARN("Event record called with unknown kernel state: {}", static_cast<int>(eState));
      break;
  }

  NCCLSEE_LOG_DEBUG("Event kernelCh recorded (rank: {}, op. id: {}, channel ID: "
                "{}). Duration: {} nanoseconds",
                event->rank, event->global_id, event->kernelCh.channelId, event->duration_ns());

  return ncclSuccess;
}
} // namespace ncclsee::core::kernel

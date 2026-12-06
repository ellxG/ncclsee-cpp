#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/core/event_types/base/event_base.hpp"
#include "ncclsee/v7/event_types/kernel_phase/kernel_phase.hpp"

namespace ncclsee::v7::kernel_phase {
inline ncclResult_t event_record(void* eHandle, const ncclProfilerEventState_t eState,
                                 const EventStateArgs_t* eStateArgs) {
  NCCLSEE_LOG_DEBUG("Event record for kernel_phase with state {}", static_cast<int>(eState));

  auto* event = static_cast<core::EventBase*>(eHandle);

  switch (eState) {
    case ncclProfilerKernelPhaseStop: {
      NCCLSEE_LOG_DEBUG("KernelPhase: Stopping channel for op. id: {}", event->global_id);
      auto* kernel_event = static_cast<KernelPhase*>(event);  //static_cast is safe here (logic)
      // Phase stop reuses kernelCh.pTimer (same single-timestamp shape); see profiler_v7.h.
      kernel_event->ptimer_stop = eStateArgs->kernelCh.pTimer;
      break;
    }
    default:
      NCCLSEE_LOG_WARN("Event record called with unknown kernel state: {}", static_cast<int>(eState));
      break;
  }

  NCCLSEE_LOG_DEBUG("Event kernelPhase recorded (rank: {}, op. id: {}, channel ID: "
                "{}, phaseId: {}). Duration: {} nanoseconds",
                event->rank, event->global_id, event->kernelPhase.channelId,
                event->kernelPhase.phaseId, event->duration_ns());

  return ncclSuccess;
}
} // namespace ncclsee::core::kernel_phase

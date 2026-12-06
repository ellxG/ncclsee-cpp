#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/v7/event_types/kernel_phase/kernel_phase.hpp"


namespace ncclsee::v7::kernel_phase {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for kernel Phase");

  auto* event = static_cast<KernelPhase*>(eHandle);

  NCCLSEE_LOG_DEBUG("KernelPhase event stopped (rank: {}, op. id: {}, channel ID: {}). "
                "Duration: {} ns",
                event->rank, event->global_id, event->kernelPhase.channelId, event->runtime_ns());

  // TODO?: Any reporting to parent is not necessary, KernelPhases works with KernelCH timestamps anyways (?)
  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::kernel_phase

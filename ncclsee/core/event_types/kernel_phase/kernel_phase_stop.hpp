#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/kernel_phase/kernel_phase.hpp"


namespace ncclsee::core::kernel_phase {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for kernel Phase");

  auto* event = static_cast<KernelPhase*>(eHandle);

  event->watch.stop();

  NCCLSEE_LOG_DEBUG("Event kernel stopped (rank: {}, op. id: {}, channel ID: {}). "
                "Duration: {} seconds",
                event->rank, event->global_id, event->kernelPhase.channelId, event->duration());

  // TODO?: Any reporting to parent is not necessary (?)
  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::kernel_phase

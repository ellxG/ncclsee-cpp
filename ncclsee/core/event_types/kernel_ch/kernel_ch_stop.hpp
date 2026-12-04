#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch.hpp"

namespace ncclsee::core::kernel {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for kernel");

  auto* event = static_cast<KernelCh*>(eHandle);

  event->watch.set_stop();

  NCCLSEE_LOG_DEBUG("Event kernel stopped (rank: {}, op. id: {}, channel ID: {}). "
                "Duration: {} seconds",
                event->rank, event->global_id, event->kernelCh.channelId, event->duration());

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::kernel

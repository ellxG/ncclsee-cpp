#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/kernel_launch/kernel_launch.hpp"

namespace ncclsee::core::kernel_launch {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for kernel launch");

  auto* event = static_cast<KernelLaunch*>(eHandle);

  NCCLSEE_LOG_DEBUG("Event kernel launch stopped (rank: {}, op. id: {}, children: {}). "
                    "Duration: {} ns",
                    event->rank, event->global_id, event->children.size(), event->duration_ns());

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::kernel_launch

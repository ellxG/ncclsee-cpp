#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/group/group.hpp"

namespace ncclsee::core::group {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for group");

  auto* event = static_cast<Group*>(eHandle);

  event->watch.set_stop();

  NCCLSEE_LOG_DEBUG("Event group stopped (rank: {}, op. id: {}, children: {}). "
                "Duration: {} seconds",
                event->rank, event->global_id, event->children.size(), event->duration());

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::group

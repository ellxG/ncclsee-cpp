#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/group_api/group_api.hpp"

namespace ncclsee::core::group_api {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for group API");

  auto* event = static_cast<GroupApi*>(eHandle);

  NCCLSEE_LOG_DEBUG("Event group API stopped (rank: {}, op. id: {}, children: {}). "
                    "Duration: {} ns",
                    event->rank, event->global_id, event->children.size(), event->duration_ns());

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::group_api

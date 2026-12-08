#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/coll_api/coll_api.hpp"

namespace ncclsee::core::coll_api {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for coll API");

  auto* event = static_cast<CollApi*>(eHandle);

  NCCLSEE_LOG_DEBUG("Event coll API stopped (rank: {}, op. id: {}, children: {}). "
                "Duration: {} ns",
                event->rank, event->global_id, event->children.size(), event->duration_ns());

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::coll_api

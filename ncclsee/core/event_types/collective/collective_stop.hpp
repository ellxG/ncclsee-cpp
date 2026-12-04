#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/collective/collective.hpp"

namespace ncclsee::core::collectives {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for collective");

  auto* event = static_cast<Collective*>(eHandle);

  event->watch.set_stop(); // Set the stop time

  NCCLSEE_LOG_DEBUG("Event collective stopped (rank: {}, op. id: {}, func: {}, "
                "count: {}, datatype: {}, children: {}). Duration: "
                "{} seconds",
                event->rank, event->global_id, event->coll.func, event->coll.count,
                event->coll.datatype, event->children.size(), event->duration());

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::collectives

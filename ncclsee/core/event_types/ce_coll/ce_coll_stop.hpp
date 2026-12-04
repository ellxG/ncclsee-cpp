#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/ce_coll/ce_coll.hpp"

namespace ncclsee::core::ce_collectives {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for collective");

  auto* event = static_cast<CeCollective*>(eHandle);

  event->watch.set_stop(); // Set the stop time

  NCCLSEE_LOG_DEBUG("Event collective stopped (rank: {}, op. id: {}, func: {}, "
                "count: {}, datatype: {}, children: {}). Duration: "
                "{} seconds",
                event->rank, event->global_id, event->ceColl.func, event->ceColl.count,
                event->ceColl.datatype, event->children.size(), event->duration());

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::ce_collectives

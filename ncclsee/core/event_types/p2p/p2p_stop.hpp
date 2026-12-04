#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/p2p/p2p.hpp"

namespace ncclsee::core::p2p {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for P2P");

  auto* event = static_cast<P2P*>(eHandle);

  event->watch.set_stop(); // Set the stop time

  NCCLSEE_LOG_DEBUG("Event P2P stopped (rank: {}, op. id: {}, func: {}, "
                "count: {}, datatype: {}, children: {}) Duration: {} seconds",
                event->rank, event->global_id, event->p2p.func, event->p2p.count,
                event->p2p.datatype, event->children.size(), event->duration());

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::p2p

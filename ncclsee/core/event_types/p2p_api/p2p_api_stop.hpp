#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/event_types/p2p_api/p2p_api.hpp"

namespace ncclsee::core::p2p_api {
inline ncclResult_t event_stop(void* eHandle) {
  NCCLSEE_LOG_DEBUG("Event stop for P2P API");

  auto* event = static_cast<P2PApi*>(eHandle);

  NCCLSEE_LOG_DEBUG("Event P2P API stopped (rank: {}, op. id: {}, children: {}). "
                    "Duration: {} ns",
                    event->rank, event->global_id, event->children.size(), event->duration_ns());

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::p2p_api

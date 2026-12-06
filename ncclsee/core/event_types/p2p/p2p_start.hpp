#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "../../context.hpp"
#include "ncclsee/core/event_types/p2p/p2p.hpp"

namespace ncclsee::core::p2p {
inline ncclResult_t event_start(void *context, void **eHandle,
                                EventDescr_t *eDescr, watch_version::Stopwatch watch) {
  NCCLSEE_LOG_DEBUG("Event start for P2P operation");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->p2pFactory.createEvent(eHandle, eDescr, watch);

  NCCLSEE_LOG_DEBUG(
      "Event P2P started (rank: {}, op. id: {}, func: {}, count: {}, "
      "datatype: {})",
      event.rank, event.global_id, event.p2p.func, event.p2p.count,
      event.p2p.datatype);

  event.report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::v4::p2p
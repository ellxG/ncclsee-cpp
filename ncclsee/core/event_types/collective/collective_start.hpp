#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/core/context.hpp"

namespace ncclsee::core::collectives {
inline ncclResult_t event_start(void* context, void** eHandle,
                                EventDescr_t* eDescr, watch_version::Stopwatch watch) {
  NCCLSEE_LOG_DEBUG("Event start for collective (function: {})", eDescr->coll.func);

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->collFactory.createEvent(eHandle, eDescr, watch);

  NCCLSEE_LOG_DEBUG("Event collective started (rank: {}, op. id: {}, func: {}, "
                "count: {}, datatype: {})",
                event.rank, event.global_id, event.coll.func, event.coll.count,
                event.coll.datatype);

  event.report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::collectives
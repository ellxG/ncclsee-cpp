#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/core/context.hpp"
#include "ncclsee/core/event_types/base/event_base.hpp"

namespace ncclsee::core::ce_collectives {
inline ncclResult_t event_start(void* context, void** eHandle,
                                EventDescr_t* eDescr, watch_version::Stopwatch watch) {
  NCCLSEE_LOG_DEBUG("Event start for CE collective (function: {})", eDescr->ceColl.func);

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->CeCollFactory.createEvent(eHandle, eDescr, watch);

  NCCLSEE_LOG_DEBUG("Event collective started (rank: {}, op. id: {}, func: {}, "
                "count: {}, datatype: {})",
                event.rank, event.global_id, event.ceColl.func, event.ceColl.count,
                event.ceColl.datatype);

  event.report_parent(); // TODO: protected against nullptr parentObj (?)

  return ncclSuccess;
}
} // namespace ncclsee::core::ce_collectives
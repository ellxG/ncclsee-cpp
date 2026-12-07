#pragma once

#include "ncclsee/core/version.hpp"

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/core/context.hpp"


namespace ncclsee::core::group {
inline ncclResult_t event_start(void* context, void** eHandle,
                                EventDescr_t* eDescr, uint64_t start_time) {
  NCCLSEE_LOG_DEBUG("Event start for group");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->groupFactory.createEvent(eHandle, eDescr, start_time);

  NCCLSEE_LOG_DEBUG("Event group started (rank: {}, op. id: {}).", event.rank, event.global_id);

  event.report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::group
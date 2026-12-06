#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/core/context.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch.hpp"

namespace ncclsee::core::kernel {
inline ncclResult_t event_start(void* context, void** eHandle,
                                EventDescr_t* eDescr, watch_version::Stopwatch watch) {
  NCCLSEE_LOG_DEBUG("Event start for kernelCh");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->kernelChFactory.createEvent(eHandle, eDescr, watch);

  NCCLSEE_LOG_DEBUG("Event kernel started (rank: {}, op. id: {}, channel ID: {}).", event.rank,
                event.global_id, event.kernelCh.channelId);

  event.report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::kernel
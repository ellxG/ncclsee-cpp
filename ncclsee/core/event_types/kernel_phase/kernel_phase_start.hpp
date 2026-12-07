#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/core/context.hpp"
#include "ncclsee/core/event_types/kernel_phase/kernel_phase.hpp"

namespace ncclsee::core::kernel_phase {
inline ncclResult_t event_start(void* context, void** eHandle,
                                EventDescr_t* eDescr,
                                uint64_t start_time) {
  NCCLSEE_LOG_DEBUG("Event start for kernel phase");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context (Kernel Phase)");
    return ncclInvalidUsage;
  }

  const auto* event = ctx->kernelPhaseFactory.createEvent(eHandle, eDescr, start_time);

  if (!event) {
    return ncclSuccess;
  }

  NCCLSEE_LOG_DEBUG("Event kernel started (rank: {}, op. id: {}, channel ID: {}).", event->rank,
                event->global_id, event->kernelCh.channelId);

  event->report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::kernel_phase
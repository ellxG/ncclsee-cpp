#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"

#include "../../context.hpp"
#include "ncclsee/v7/event_types/kernel_phase/kernel_phase.hpp"

namespace ncclsee::v7::kernel_phase {
inline ncclResult_t event_start(void* context, void** eHandle,
                                EventDescr_t* eDescr,
                                watch_version::Stopwatch watch) {
  NCCLSEE_LOG_DEBUG("Event start for kernel phase");

  auto* ctx = static_cast<Context*>(context);
  if (!ctx) {
    NCCLSEE_LOG_ERROR("Event start called with null context (Kernel Phase)");
    return ncclInvalidUsage;
  }

  const auto& event = ctx->kernelPhaseFactory.createEvent(eHandle, eDescr, watch);

  NCCLSEE_LOG_DEBUG("Event kernel phase started (rank: {}, op. id: {}, channel ID: {}).", event.rank,
                event.global_id, event.kernelPhase.channelId);

  event.report_parent();

  return ncclSuccess;
}
} // namespace ncclsee::core::kernel_phase
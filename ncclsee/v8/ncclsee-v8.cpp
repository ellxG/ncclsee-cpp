#include "ncclsee/v8/ncclsee-v8.hpp"

#include <chrono>
#include <iostream>

#include "ncclsee/utils/logger.hpp"

#include "ncclsee/core/context.hpp"
#include "ncclsee/core/event_types/ce_coll/ce_coll_start.hpp"
#include "ncclsee/core/event_types/ce_coll/ce_coll_stop.hpp"
#include "ncclsee/core/event_types/coll_api/coll_api_start.hpp"
#include "ncclsee/core/event_types/coll_api/coll_api_stop.hpp"
#include "ncclsee/core/event_types/collective/collective_start.hpp"
#include "ncclsee/core/event_types/collective/collective_stop.hpp"
#include "ncclsee/core/event_types/group/group_start.hpp"
#include "ncclsee/core/event_types/group/group_stop.hpp"
#include "ncclsee/core/event_types/group_api/group_api_start.hpp"
#include "ncclsee/core/event_types/group_api/group_api_stop.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch_record.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch_start.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch_stop.hpp"
#include "ncclsee/core/event_types/kernel_launch/kernel_launch_start.hpp"
#include "ncclsee/core/event_types/kernel_launch/kernel_launch_stop.hpp"
#include "ncclsee/core/event_types/p2p/p2p_start.hpp"
#include "ncclsee/core/event_types/p2p/p2p_stop.hpp"
#include "ncclsee/core/event_types/p2p_api/p2p_api_start.hpp"
#include "ncclsee/core/event_types/p2p_api/p2p_api_stop.hpp"
#include "ncclsee/core/event_types/proxy/proxy_record.hpp"
#include "ncclsee/core/event_types/proxy/proxy_start.hpp"
#include "ncclsee/core/event_types/proxy/proxy_stop.hpp"
#include "ncclsee/core/event_types/kernel_phase/kernel_phase_record.hpp"
#include "ncclsee/core/event_types/kernel_phase/kernel_phase_start.hpp"
#include "ncclsee/core/event_types/kernel_phase/kernel_phase_stop.hpp"

ncclProfiler_v8_t ncclProfiler_v8 = {.name = ncclsee::v8::plugin_name,
                                     .init = ncclsee::v8::init,
                                     .startEvent = ncclsee::v8::event_start,
                                     .stopEvent = ncclsee::v8::event_stop,
                                     .recordEventState = ncclsee::v8::event_record,
                                     .finalize = ncclsee::v8::finalize};

namespace ncclsee::v8 {
static constexpr auto defaultEActivationMask =
    ncclProfileColl | ncclProfileP2p | ncclProfileKernelCh | ncclProfileKernelPhase;

static time_point_t start_time;

static uint64_t resolve_ts(const ncclProfilerEventDescr_v8_t* eDescr) noexcept {
  if (eDescr && eDescr->tsCpu != NCCL_PROFILER_TS_NONE) {
    return eDescr->tsCpu;
  }
  return utils::measure_time_ns();
}


ncclResult_t init(void** context, uint64_t commId, int* eActivationMask, const char* commName,
                  int nNodes, int nranks, int rank, ncclDebugLogger_t logfn,
                  ncclProfilerConfig_v8_t* config) {
  start_time = time_point_t::clock::now();

  NCCLSEE_LOG_INFO("Initialization started");

  NCCLSEE_LOG_INFO("Communicator \"{}\" (ID: {}) with {} nodes, {} ranks, rank {}",
               commName ? commName : "unknown", commId, nNodes, nranks, rank);

  if (config) {
    config->cpuClock = ncclProfilerCpuClockMonotonic; // activate NCCL's timestamps
  }


  static std::once_flag init_flag;
  std::call_once(init_flag, [&]() {
    const char* str = getenv("NCCL_PROFILE_EVENT_MASK");
    __atomic_store_n(eActivationMask, str ? atoi(str) : defaultEActivationMask, __ATOMIC_RELAXED);
  });

  NCCLSEE_LOG_INFO("Event activation mask set to {}", *eActivationMask);

  NCCLSEE_LOG_DEBUG("Collective profiling is enabled: {}",
                (*eActivationMask & ncclProfileColl) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("P2P profiling is enabled: {}", (*eActivationMask & ncclProfileP2p) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Proxy operation profiling is enabled: {}",
                (*eActivationMask & ncclProfileProxyOp) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Copy Engine Collective profiling is enabled: {}",
                (*eActivationMask & ncclProfileCeColl) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Copy Engine Collective profiling is enabled: {}",
                (*eActivationMask & ncclProfileKernelPhase) ? "yes" : "no");
  // TODO Handle CeCollectives (Polling?)

  *context = new core::Context(Metadata(commName, commId, nNodes, nranks));
  if (!*context) {
    NCCLSEE_LOG_ERROR("Failed to allocate context");
    return ncclSystemError;
  }

  NCCLSEE_LOG_INFO("Initialized successfully");

  return ncclSuccess;
}

ncclResult_t finalize(void* context) {
  const auto end_time = time_point_t::clock::now();

  const auto duration = std::chrono::duration<double>(end_time - start_time).count();

  NCCLSEE_LOG_INFO("Finalizing after {} seconds", duration);

  if (context) {
    delete static_cast<core::Context*>(context);
  } else {
    NCCLSEE_LOG_ERROR("Finalize called with null context");
    return ncclInvalidUsage;
  }

  NCCLSEE_LOG_INFO("Shutdown complete");

  return ncclSuccess;
}

ncclResult_t event_start(void* context, void** eHandle, ncclProfilerEventDescr_v8_t* eDescr) {
  NCCLSEE_LOG_TRACE("Event start for type {}", core::type_to_str(eDescr->type));
  *eHandle = nullptr;

  uint64_t start_time = resolve_ts(eDescr);

  switch (eDescr->type) {
    case ncclProfileGroupApi:
      return core::group_api::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileCollApi:
      return core::coll_api::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileP2pApi:
      return core::p2p_api::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileGroup:
      return core::group::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileColl:
      return core::collectives::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileP2p:
      return core::p2p::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileProxyOp:
    case ncclProfileProxyStep:
    case ncclProfileProxyCtrl:
      return core::proxy::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileKernelCh:
      return core::kernel::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileNetPlugin:
      NCCLSEE_LOG_WARN("NCCLSEE Profiler does not support netPlugin event_types");
      return ncclSuccess;
    case ncclProfileKernelLaunch:
      return core::kernel_launch::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileCeColl:
      return core::ce_collectives::event_start(context, eHandle, eDescr, start_time);
    case ncclProfileCeSync:
      NCCLSEE_LOG_WARN("NCCLSEE Profiler does not support CeSync event_types");
      return ncclSuccess;
    case ncclProfileCeBatch:
      NCCLSEE_LOG_WARN("NCCLSEE Profiler does not support CeBatch event_types");
      return ncclSuccess;
    case ncclProfileKernelPhase:
      return core::kernel_phase::event_start(context, eHandle, eDescr, start_time);
    default:
      NCCLSEE_LOG_ERROR("Event start called with unknown type: {}", eDescr->type);
      return ncclInvalidUsage; // Unsupported event type
  }
}

ncclResult_t event_stop(void* eHandle, ncclProfilerEventDescr_v8_t* eDescr) {
  if (eHandle == nullptr) {
    NCCLSEE_LOG_TRACE("Event stop  called with NULL handle");
    return ncclSuccess;
  }
  auto* event = static_cast<core::EventBase*>(eHandle);

  NCCLSEE_LOG_TRACE("Event stop for type {}", core::type_to_str(event->type));

  event->stop_time = resolve_ts(eDescr);
  event->stopped = true;

  switch (event->type) {
    case ncclProfileGroup:
      return core::group::event_stop(eHandle);
    case ncclProfileColl:
      return core::collectives::event_stop(eHandle);
    case ncclProfileP2p:
      return core::p2p::event_stop(eHandle);
    case ncclProfileProxyOp:
    case ncclProfileProxyStep:
    case ncclProfileProxyCtrl:
      return core::proxy::event_stop(eHandle);
    case ncclProfileKernelCh:
      return core::kernel::event_stop(eHandle);
    case ncclProfileNetPlugin:
      NCCLSEE_LOG_WARN("NCCLSEE Profiler does not support netPlugin event_types");
      return ncclSuccess;
    case ncclProfileGroupApi:
      return core::group_api::event_stop(eHandle);
    case ncclProfileCollApi:
      return core::coll_api::event_stop(eHandle);
    case ncclProfileP2pApi:
      return core::p2p_api::event_stop(eHandle);
    case ncclProfileKernelLaunch:
      return core::kernel_launch::event_stop(eHandle);
    case ncclProfileCeColl:
      return core::ce_collectives::event_stop(eHandle);
    case ncclProfileCeSync:
      NCCLSEE_LOG_WARN("NCCLSEE Profiler does not support CeSync event_types");
      return ncclSuccess;
    case ncclProfileCeBatch:
      NCCLSEE_LOG_WARN("NCCLSEE Profiler does not support CeBatch event_types");
      return ncclSuccess;
    case ncclProfileKernelPhase:
      return core::kernel_phase::event_stop(eHandle);
    default:
      NCCLSEE_LOG_ERROR("Event stop called with unknown type: {}", event->type);
      return ncclInvalidUsage; // Unsupported event type
  }
}

ncclResult_t event_record(void* eHandle, const ncclProfilerEventState_v8_t eState,
                          ncclProfilerEventStateArgs_v8_t* eStateArgs) {
  if (eHandle == nullptr) {
    NCCLSEE_LOG_TRACE("Event record called with NULL handle");
    return ncclSuccess;
  }
  auto* event = static_cast<core::EventBase*>(eHandle);

  NCCLSEE_LOG_TRACE("Event record received for event of type {}", core::type_to_str(event->type));

  switch (event->type) {
    case ncclProfileGroupApi:
      NCCLSEE_LOG_WARN("Received event_record for GroupApi, which is not supported");
      return ncclSuccess;
    case ncclProfileCollApi:
      NCCLSEE_LOG_WARN("Received event_record for CollApi, which is not supported");
      return ncclSuccess;
    case ncclProfileP2pApi:
      NCCLSEE_LOG_WARN("Received event_record for P2pApi, which is not supported");
      return ncclSuccess;
    case ncclProfileKernelLaunch:
      NCCLSEE_LOG_WARN("Received event_record for KernelLaunch, which is not supported");
      return ncclSuccess;
    case ncclProfileGroup:
      NCCLSEE_LOG_WARN("Received event_record for Group, which is not supported");
      return ncclSuccess;
    case ncclProfileColl:
      NCCLSEE_LOG_WARN("Received event_record for Collective, which is not supported");
      return ncclSuccess;
    case ncclProfileP2p:
      NCCLSEE_LOG_WARN("Received event_record for P2P, which is not supported");
      return ncclSuccess;
    case ncclProfileKernelCh:
      return core::kernel::event_record(eHandle, eState, eStateArgs);
    case ncclProfileProxyOp:
    case ncclProfileProxyStep:
    case ncclProfileProxyCtrl:
      return core::proxy::event_record(eHandle, eState, eStateArgs);
    case ncclProfileNetPlugin:
      NCCLSEE_LOG_WARN("Received event_record for NetPlugin, which is not supported");
    case ncclProfileKernelPhase:
      return core::kernel_phase::event_record(eHandle, eState, eStateArgs);
    default:
      NCCLSEE_LOG_ERROR("Event record called with unknown type: {}", event->type);
      return ncclInvalidUsage; // Unsupported event type
  }
}
} // namespace ncclsee::v8

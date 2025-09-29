#include "ncclsee/v4/ncclsee-v4.hpp"

#include <chrono>
#include <iostream>
#include <mutex>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/v4/events/record/record.hpp"
#include "ncclsee/v4/events/start/start.hpp"
#include "ncclsee/v4/events/stop/stop.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

ncclProfiler_v4_t ncclProfiler_v4 = {.name = ncclsee::v4::plugin_name,
                                     .init = ncclsee::v4::init,
                                     .startEvent = ncclsee::v4::event_start,
                                     .stopEvent = ncclsee::v4::event_stop,
                                     .recordEventState =
                                         ncclsee::v4::event_record,
                                     .finalize = ncclsee::v4::finalize};

namespace ncclsee::v4 {
static constexpr auto defaultEActivationMask =
    ncclProfileColl | ncclProfileP2p | ncclProfileProxyOp |
    ncclProfileProxyStep | ncclProfileKernelCh;

static time_point_t start_time;

ncclResult_t init(void **context, int *eActivationMask, const char *commName,
                  uint64_t commHash, int nNodes, int nranks, int rank,
                  ncclDebugLogger_t logfn) {
    start_time = time_point_t::clock::now();

    logger::info("Initialization started");

    logger::info(
        "Communicator \"{}\" (hash: {}) with {} nodes, {} ranks, rank {}",
        commName ? commName : "unknown", utils::comm_hash_to_str(commHash),
        nNodes, nranks, rank);

    static std::once_flag init_flag;
    std::call_once(init_flag, [&]() {
        const char *str = getenv("NCCL_PROFILE_EVENT_MASK");
        __atomic_store_n(eActivationMask,
                         str ? atoi(str) : defaultEActivationMask,
                         __ATOMIC_RELAXED);
    });

    logger::info("Event activation mask set to {}", *eActivationMask);

    logger::debug("Collective profiling is enabled: {}",
                  (*eActivationMask & ncclProfileColl) ? "yes" : "no");
    logger::debug("P2P profiling is enabled: {}",
                  (*eActivationMask & ncclProfileP2p) ? "yes" : "no");
    logger::debug("Proxy operation profiling is enabled: {}",
                  (*eActivationMask & ncclProfileProxyOp) ? "yes" : "no");

    *context = new ncclsee::v4::Context();
    if (!*context) {
        logger::error("Failed to allocate context");
        return ncclSystemError;
    }

    auto ctx = static_cast<ncclsee::v4::Context *>(*context);
    ctx->comm_name = commName;
    ctx->comm_hash = commHash;
    ctx->n_nodes = nNodes;
    ctx->n_ranks = nranks;

    logger::info("Initialized successfully");

    return ncclSuccess;
}

ncclResult_t finalize(void *context) {
    const auto end_time = time_point_t::clock::now();

    const auto duration =
        std::chrono::duration<double>(end_time - start_time).count();

    logger::info("Finalizing after {} seconds", duration);

    if (context) {
        delete static_cast<ncclsee::v4::Context *>(context);
    } else {
        logger::error("Finalize called with null context");
        return ncclInvalidUsage;
    }

    logger::info("Shutdown complete");

    return ncclSuccess;
}

ncclResult_t event_start(void *context, void **eHandle,
                         ncclProfilerEventDescr_v4_t *eDescr) {
    logger::trace("Event start for type {}", eDescr->type);

    switch (eDescr->type) {
    case ncclProfileGroup:
        return ncclsee::v4::group::event_start(context, eHandle, eDescr);
    case ncclProfileColl:
        return ncclsee::v4::collectives::event_start(context, eHandle, eDescr);
    case ncclProfileP2p:
        return ncclsee::v4::p2p::event_start(context, eHandle, eDescr);
    case ncclProfileProxyOp:
    case ncclProfileProxyStep:
    case ncclProfileProxyCtrl:
        return ncclsee::v4::proxy::event_start(context, eHandle, eDescr);
    case ncclProfileKernelCh:
        return ncclsee::v4::kernel::event_start(context, eHandle, eDescr);
    case ncclProfileNetPlugin:
        logger::warn("NCCLSEE Profiler does not support netPlugin events");
        return ncclSuccess;
    default:
        logger::error("Event start called with unknown type: {}", eDescr->type);
        return ncclInvalidUsage; // Unsupported event type
    }
}

ncclResult_t event_stop(void *eHandle) {
    auto *event = static_cast<EventBase *>(eHandle);

    logger::trace("Event stop for type {}", event->type);

    switch (event->type) {
    case ncclProfileGroup:
        return ncclsee::v4::group::event_stop(eHandle);
    case ncclProfileColl:
        return ncclsee::v4::collectives::event_stop(eHandle);
    case ncclProfileP2p:
        return ncclsee::v4::p2p::event_stop(eHandle);
    case ncclProfileProxyOp:
    case ncclProfileProxyStep:
    case ncclProfileProxyCtrl:
        return ncclsee::v4::proxy::event_stop(eHandle);
    case ncclProfileKernelCh:
        return ncclsee::v4::kernel::event_stop(eHandle);
    case ncclProfileNetPlugin:
        logger::warn("NCCLSEE Profiler does not support netPlugin events");
        return ncclSuccess;
    default:
        logger::error("Event stop called with unknown type: {}", event->type);
        return ncclInvalidUsage; // Unsupported event type
    }
}

ncclResult_t event_record(void *eHandle,
                          const ncclProfilerEventState_v4_t eState,
                          ncclProfilerEventStateArgs_v4_t *eStateArgs) {
    auto *event = static_cast<EventBase *>(eHandle);

    logger::trace("Event record received for event of type {}", event->type);

    switch (event->type) {
    case ncclProfileGroup:
        logger::warn("Received event_record for Group, which is not supported");
        return ncclSuccess;
    case ncclProfileColl:
        logger::warn(
            "Received event_record for Collective, which is not supported");
        return ncclSuccess;
    case ncclProfileP2p:
        logger::warn("Received event_record for P2P, which is not supported");
        return ncclSuccess;
    case ncclProfileKernelCh:
        return ncclsee::v4::kernel::event_record(eHandle, eState, eStateArgs);
    case ncclProfileProxyOp:
    case ncclProfileProxyStep:
    case ncclProfileProxyCtrl:
        return ncclsee::v4::proxy::event_record(eHandle, eState, eStateArgs);
    case ncclProfileNetPlugin:
        logger::warn(
            "Received event_record for NetPlugin, which is not supported");
        return ncclSuccess;
    default:
        logger::error("Event record called with unknown type: {}", event->type);
        return ncclInvalidUsage; // Unsupported event type
    }
}

} // namespace ncclsee::v4
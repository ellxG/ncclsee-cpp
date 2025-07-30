#include "ncclsee/v4/ncclsee-v4.hpp"

#include <chrono>
#include <iostream>
#include <mutex>

#include "ncclsee/v4/utils/cupti_helpers.hpp"
#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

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
static const int defaultEActivationMask =
    ncclProfileColl | ncclProfileP2p | ncclProfileProxyOp;

static time_point_t start_time;

ncclResult_t init(void **context, int *eActivationMask, const char *commName,
                  uint64_t commHash, int nNodes, int nranks, int rank,
                  ncclDebugLogger_t logfn) {
    start_time = time_point_t::clock::now();

    logger::info("NCCLSEE Profiler initialization started");

    logger::info(
        "Communicator \"{}\" (hash: {}) with {} nodes, {} ranks, rank {}",
        commName ? commName : "unknown", commHash, nNodes, nranks, rank);

    static std::once_flag init_flag;
    std::call_once(init_flag, [&]() {
        const char *str = getenv("NCCL_PROFILE_EVENT_MASK");
        __atomic_store_n(eActivationMask,
                         str ? atoi(str) : defaultEActivationMask,
                         __ATOMIC_RELAXED);
    });

    logger::info("NCCLSEE Profiler event activation mask set to {}",
                 *eActivationMask);

    logger::debug("Collective profiling is enabled: {}",
                  (*eActivationMask & ncclProfileColl) ? "yes" : "no");
    logger::debug("P2P profiling is enabled: {}",
                  (*eActivationMask & ncclProfileP2p) ? "yes" : "no");
    logger::debug("Proxy operation profiling is enabled: {}",
                  (*eActivationMask & ncclProfileProxyOp) ? "yes" : "no");

    ncclsee::v4::cupti::init();

    *context = new ncclsee::v4::Context();
    if (!*context) {
        logger::error("Failed to allocate context for NCCLSEE Profiler");
        return ncclSystemError;
    }

    logger::info("NCCLSEE Profiler initialized successfully");

    return ncclSuccess;
}

ncclResult_t finalize(void *context) {
    auto end_time = time_point_t::clock::now();

    const auto duration =
        std::chrono::duration<double>(end_time - start_time).count();

    logger::info("NCCLSEE Profiler finalizing after {} seconds", duration);

    ncclsee::v4::cupti::finalize();

    if (context) {
        delete static_cast<ncclsee::v4::Context *>(context);
        context = nullptr;
    } else {
        logger::error("NCCLSEE Profiler finalize called with null context");
        return ncclInvalidUsage;
    }

    logger::info("NCCLSEE Profiler shutdown complete");

    return ncclSuccess;
}

ncclResult_t event_start(void *context, void **eHandle,
                         ncclProfilerEventDescr_v4_t *eDescr) {
    logger::trace("NCCLSEE Profiler event start for type {}", eDescr->type);

    switch (eDescr->type) {
    case ncclProfileGroup:
        return ncclsee::v4::group::event_start(context, eHandle, eDescr);
    case ncclProfileColl:
        return ncclsee::v4::collectives::event_start(context, eHandle, eDescr);
    case ncclProfileP2p:
        return ncclsee::v4::p2p::event_start(context, eHandle, eDescr);
    // TODO: Add support for other event types if needed
    default:
        return ncclInvalidUsage; // Unsupported event type
    }
}

ncclResult_t event_stop(void *eHandle) {
    EventBase *event = static_cast<EventBase *>(eHandle);

    switch (event->type) {
    case ncclProfileGroup:
        return ncclsee::v4::group::event_stop(eHandle);
    case ncclProfileColl:
        return ncclsee::v4::collectives::event_stop(eHandle);
    case ncclProfileP2p:
        return ncclsee::v4::p2p::event_stop(eHandle);
    // TODO: Add support for other event types if needed
    default:
        return ncclInvalidUsage; // Unsupported event type
    }
}

ncclResult_t event_record(void *eHandle, ncclProfilerEventState_v4_t eState,
                          ncclProfilerEventStateArgs_v4_t *eStateArgs) {
    return ncclSuccess;
}

} // namespace ncclsee::v4
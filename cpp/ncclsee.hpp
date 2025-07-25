#pragma once

#include <chrono>
#include <iostream>
#include <mutex>

// Profiler interface from NCCL
#include <nccl/profiler.h>

#include "utils/cupti_helpers.hpp"
#include "utils/env_vars.hpp"
#include "utils/logger.hpp"
#include "utils/utils.hpp"

#include "events/v2/start/start.hpp"
#include "events/v2/stop/stop.hpp"

#include "events/v2/context.hpp"
#include "events/v2/event.hpp"

namespace ncclsee {

static const char plugin_name[32] = "NCCLSEE Profiler";

static const int defaultEActivationMask =
    ncclProfileColl | ncclProfileP2p | ncclProfileProxyOp;

static std::chrono::time_point<std::chrono::system_clock> start_time;

ncclResult_t init(void **context, int *eActivationMask) {
    start_time = std::chrono::system_clock::now();
    logger::info("NCCLSEE Profiler initialized");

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

    ncclsee::cupti::init();

    *context = new ncclsee::Context();
    if (!*context) {
        logger::error("Failed to allocate context for NCCLSEE Profiler");
        return ncclSystemError;
    }

    return ncclSuccess;
}

ncclResult_t finalize(void *context) {
    auto end_time = std::chrono::system_clock::now();
    const auto duration =
        std::chrono::duration<double>(end_time - start_time).count();

    ncclsee::cupti::finalize();

    if (context) {
        delete static_cast<ncclsee::Context *>(context);
        context = nullptr;
    } else {
        logger::error("NCCLSEE Profiler finalize called with null context");
        return ncclInvalidUsage;
    }

    logger::info("NCCLSEE Profiler finalized after {:.2f} seconds", duration);
    return ncclSuccess;
}

ncclResult_t event_start(void *context, void **eHandle,
                         ncclProfilerEventDescr_v2_t *eDescr) {
    logger::trace("NCCLSEE Profiler event start for type {}", eDescr->type);

    switch (eDescr->type) {
    case ncclProfileGroup:
        return ncclsee::group::event_start(context, eHandle, eDescr);
    case ncclProfileColl:
        return ncclsee::collectives::event_start(context, eHandle, eDescr);
    case ncclProfileP2p:
        return ncclsee::p2p::event_start(context, eHandle, eDescr);
    // TODO: Add support for other event types if needed
    default:
        return ncclInvalidUsage; // Unsupported event type
    }
}

ncclResult_t event_stop(void *eHandle) {
    EventBase *event = static_cast<EventBase *>(eHandle);

    switch (event->type) {
    case ncclProfileGroup:
        return ncclsee::group::event_stop(eHandle);
    case ncclProfileColl:
        return ncclsee::collectives::event_stop(eHandle);
    case ncclProfileP2p:
        return ncclsee::p2p::event_stop(eHandle);
    // TODO: Add support for other event types if needed
    default:
        return ncclInvalidUsage; // Unsupported event type
    }
}

ncclResult_t event_record(void *eHandle, ncclProfilerEventState_v2_t eState,
                          ncclProfilerEventStateArgs_v2_t *eStateArgs) {
    return ncclSuccess;
}

} // namespace ncclsee

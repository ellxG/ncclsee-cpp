#pragma once

#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::collectives {
inline ncclResult_t event_stop(void *eHandle) {
    auto *event = static_cast<Collective *>(eHandle);
    if (!event) {
        logger::error(
            "NCCLSEE Profiler event stop called with null event handle");
        return ncclInvalidUsage;
    }

    event->stop = time_point_t::clock::now(); // Set the stop time

    const auto duration =
        std::chrono::duration<double>(event->stop - event->start).count();

    if (!event->coll.func) {
        logger::warn("NCCLSEE Profiler event stop (idx: {}) called with null "
                     "collective function",
                     event->idx);
    } else {
        logger::debug(
            "NCCLSEE Profiler event stop (idx: {}) for collective (function: {})",
            event->idx, event->coll.func);
    }

    return ncclSuccess;
}
} // namespace ncclsee::v4::collectives

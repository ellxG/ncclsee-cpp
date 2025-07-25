#pragma once

#include <nccl/profiler.h>

#include <iostream>

#include "utils/env_vars.hpp"
#include "utils/logger.hpp"
#include "utils/utils.hpp"

#include "events/v2/context.hpp"
#include "events/v2/event.hpp"

namespace ncclsee::collectives {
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

    if (!event->coll.name) {
        logger::warn("NCCLSEE Profiler event stop (idx: {}) called with null "
                     "collective name",
                     event->idx);
    } else {
        logger::debug(
            "NCCLSEE Profiler event stop (idx: {}) for collective (name: {})",
            event->idx, event->coll.name);
    }

    return ncclSuccess;
}
} // namespace ncclsee::collectives

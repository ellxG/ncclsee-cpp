#pragma once

#include <nccl/profiler.h>

#include <iostream>

#include "utils/env_vars.hpp"
#include "utils/logger.hpp"
#include "utils/utils.hpp"

#include "events/v2/context.hpp"
#include "events/v2/event.hpp"

namespace ncclsee::group {
inline ncclResult_t event_stop(void *eHandle) {
    logger::debug("NCCLSEE Profiler event stop for group");

    Group *event = reinterpret_cast<Group *>(eHandle);
    if (!event) {
        logger::error(
            "NCCLSEE Profiler event stop called with null event handle");
        return ncclInvalidUsage;
    }

    // Set the stop time for the group event
    event->stop = time_point_t::clock::now();

    const auto duration =
        std::chrono::duration<double>(event->stop - event->start).count();

    // Calculate the duration of the group event
    logger::trace(
        "NCCLSEE Profiler group event stopped at index {} with duration {}",
        event->idx, duration);

    return ncclSuccess;
}
} // namespace ncclsee::group

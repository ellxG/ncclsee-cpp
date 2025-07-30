#pragma once

#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::collectives {
inline ncclResult_t event_stop(void *eHandle) {
    logger::debug("Event stop for collective");

    auto *event = reinterpret_cast<Collective *>(eHandle);

    event->stop = time_point_t::clock::now(); // Set the stop time

    const auto duration =
        std::chrono::duration<double>(event->stop - event->start).count();

    logger::debug("Event collective stopped (idx: {}, function: {}). Duration: "
                  "{} seconds",
                  event->idx, event->coll.func, duration);

    return ncclSuccess;
}
} // namespace ncclsee::v4::collectives

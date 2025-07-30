#pragma once

#include <nccl/profiler.h>

#include <iostream>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::p2p {
inline ncclResult_t event_stop(void *eHandle) {
    logger::debug("Event stop for P2P");

    auto *event = reinterpret_cast<P2P *>(eHandle);

    event->stop = time_point_t::clock::now(); // Set the stop time

    const auto duration =
        std::chrono::duration<double>(event->stop - event->start).count();

    logger::debug("Event P2P stopped (idx: {}, function: {}, peer: {}). "
                  "Duration: {} seconds",
                  event->idx, event->p2p.func, event->p2p.peer, duration);

    return ncclSuccess;
}
} // namespace ncclsee::v4::p2p

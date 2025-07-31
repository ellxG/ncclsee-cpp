#pragma once

#include <nccl/profiler.h>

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

    logger::debug("Event P2P stopped (rank: {}, idx: {}, func: {}, "
                  "count: {}, datatype: {}, children: {}) Duration: {} seconds",
                  event->rank, event->idx, event->p2p.func, event->p2p.count,
                  event->p2p.datatype, event->children.size(), duration);

    event->report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::p2p

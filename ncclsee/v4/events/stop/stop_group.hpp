#pragma once

#include <nccl/profiler.h>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::group {
inline ncclResult_t event_stop(void *eHandle) {
    logger::debug("Event stop for group");

    auto *event = reinterpret_cast<Group *>(eHandle);

    event->stop = time_point_t::clock::now();

    const auto duration =
        std::chrono::duration<double>(event->stop - event->start).count();

    logger::debug(
        "Event group stopped (rank: {}, idx: {}, children: {}). Duration: {} seconds",
        event->rank, event->idx, event->children.size(), duration);

    event->report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::group

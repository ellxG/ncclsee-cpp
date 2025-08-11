#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::group {
inline ncclResult_t event_stop(void *eHandle) {
    logger::debug("Event stop for group");

    auto *event = static_cast<Group *>(eHandle);

    event->stop = time_point_t::clock::now();

    logger::debug("Event group stopped (rank: {}, op. id: {}, children: {}). "
                  "Duration: {} seconds",
                  event->rank, event->operation_id, event->children.size(),
                  event->duration());

    event->report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::group

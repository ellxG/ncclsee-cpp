#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::collectives {
inline ncclResult_t event_stop(void *eHandle) {
    logger::debug("Event stop for collective");

    auto *event = static_cast<Collective *>(eHandle);

    event->stop = time_point_t::clock::now(); // Set the stop time

    logger::debug("Event collective stopped (rank: {}, op. id: {}, func: {}, "
                  "count: {}, datatype: {}, children: {}). Duration: "
                  "{} seconds",
                  event->rank, event->operation_id, event->coll.func,
                  event->coll.count, event->coll.datatype,
                  event->children.size(), event->duration());

    event->report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::collectives

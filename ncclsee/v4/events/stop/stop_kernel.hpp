#pragma once

#include <nccl/profiler.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::kernel {
inline ncclResult_t event_stop(void *eHandle) {
    logger::debug("Event stop for kernel");

    auto *event = static_cast<KernelCh *>(eHandle);

    event->stop = time_point_t::clock::now();

    logger::debug("Event kernel stopped (rank: {}, op. id: {}, channel ID: {}). "
                  "Duration: {} seconds",
                  event->rank, event->operation_id, event->kernelCh.channelId,
                  event->duration());

    event->report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel

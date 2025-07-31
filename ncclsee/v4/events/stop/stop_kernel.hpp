#pragma once

#include <nccl/profiler.h>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::kernel {
inline ncclResult_t event_stop(void *eHandle) {
    logger::debug("Event stop for kernel");

    auto *event = reinterpret_cast<KernelCh *>(eHandle);

    event->stop = time_point_t::clock::now(); // Set the stop time

    const auto duration =
        std::chrono::duration<double>(event->stop - event->start).count();

    logger::debug("Event kernel stopped (rank: {}, idx: {}, channel ID: {}). "
                  "Duration: {} seconds",
                  event->rank, event->idx, event->kernelCh.channelId, duration);

    event->report_parent();

    return ncclSuccess;
}
} // namespace ncclsee::v4::kernel

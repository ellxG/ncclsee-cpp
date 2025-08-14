#pragma once

#include <nlohmann/json.hpp>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer::kernelCh {

inline void write(const KernelCh *event, FILE *file) {
    nlohmann::json args = {
        {"channelId", event->kernelCh.channelId},
        {"pTimerStart", event->ptimer_start},
        {"pTimerEnd", event->ptimer_stop},
        {"duration_us", event->duration() * 1e6} // Convert to microseconds
    };

    common::write("KernelCh", "KERNEL_CH", event, file, args);
}

} // namespace ncclsee::v4::tracer::kernelCh
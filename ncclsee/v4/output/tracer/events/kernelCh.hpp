#pragma once

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer::kernelCh {

inline void write_start(const KernelCh &k, FILE *file) {
    std::map<std::string, std::string> args;
    args["channelId"] = std::to_string(k.kernelCh.channelId);
    args["pTimerStart"] = std::to_string(k.ptimer_start);
    args["pTimerEnd"] = std::to_string(k.ptimer_stop);
    args["duration_us"] = std::to_string(k.duration() * 1e6); // Convert to us

    common::print_start("KernelCh", "KERNEL_CH", &k, file, args);
}

inline void write_end(const KernelCh &k, FILE *file) {
    common::print_end("KernelCh", "KERNEL_CH", &k, file);
}

inline void write(const KernelCh *event, FILE *file) {
    write_start(*event, file);
    // KernelCh should have no children
    write_end(*event, file);
}

} // namespace ncclsee::v4::tracer::kernelCh
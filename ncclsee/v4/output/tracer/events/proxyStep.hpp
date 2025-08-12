#pragma once

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

namespace ncclsee::v4::tracer::proxyStep {

inline void write_start(const ProxyStep &step, FILE *file) {
    std::map<std::string, std::string> args;
    args["step"] = std::to_string(step.proxyStep.step);

    common::print_start("ProxyStep", "PROXY_STEP", &step, file, args);
}

inline void write_end(const ProxyStep &step, FILE *file) {
    common::print_end("ProxyStep", "PROXY_STEP", &step, file);
}

inline void write(const ProxyStep *event, FILE *file) {
    write_start(*event, file);

    for (const auto *child : event->children) {
        write_event(child, file);
    }

    write_end(*event, file);
}

} // namespace ncclsee::v4::tracer::proxyStep
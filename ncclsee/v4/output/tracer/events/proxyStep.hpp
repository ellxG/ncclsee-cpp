#pragma once

#include <nlohmann/json.hpp>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

namespace ncclsee::v4::tracer::proxyStep {

inline void write(const ProxyStep *event, FILE *file) {
    nlohmann::json args = {{"step", event->proxyStep.step}};

    common::write("ProxyStep", "PROXY_STEP", event, file, args);

    for (const auto *child : event->children) {
        write_event(child, file);
    }
}

} // namespace ncclsee::v4::tracer::proxyStep
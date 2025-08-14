#pragma once

#include <nlohmann/json.hpp>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

namespace ncclsee::v4::tracer::proxyOp {

inline void write(const ProxyOp *event, FILE *file) {
    nlohmann::json args = {{"channelId", event->proxyOp.channelId},
                           {"chunkSize", event->proxyOp.chunkSize},
                           {"isSend", event->proxyOp.isSend ? "true" : "false"},
                           {"nSteps", event->proxyOp.nSteps},
                           {"peer", event->proxyOp.peer}};

    common::write("ProxyOp", "PROXY_OP", event, file, args);

    for (const auto *child : event->children) {
        write_event(child, file);
    }
}

} // namespace ncclsee::v4::tracer::proxyOp
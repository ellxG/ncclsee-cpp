#pragma once

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

namespace ncclsee::v4::tracer::proxyOp {

inline void write_start(const ProxyOp &op, FILE *file) {
    std::map<std::string, std::string> args;
    args["channelId"] = std::to_string(op.proxyOp.channelId);
    args["chunkSize"] = std::to_string(op.proxyOp.chunkSize);
    args["isSend"] = op.proxyOp.isSend ? "true" : "false";
    args["nSteps"] = std::to_string(op.proxyOp.nSteps);
    args["peer"] = std::to_string(op.proxyOp.peer);

    common::print_start("ProxyOp", "PROXY_OP", &op, file, args);
}

inline void write_end(const ProxyOp &op, FILE *file) {
    common::print_end("ProxyOp", "PROXY_OP", &op, file);
}

inline void write(const ProxyOp *event, FILE *file) {
    write_start(*event, file);

    for (const auto *child : event->children) {
        write_event(child, file);
    }

    write_end(*event, file);
}

} // namespace ncclsee::v4::tracer::proxyOp
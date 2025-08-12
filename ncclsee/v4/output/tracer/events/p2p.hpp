#pragma once

#include "ncclsee/v4/output/tracer/events/events.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

namespace ncclsee::v4::tracer::p2p {

inline void write_start(const P2P &p, FILE *file) {
    std::map<std::string, std::string> args;
    args["count"] = std::to_string(p.p2p.count);
    args["datatype"] = p.p2p.datatype;
    args["nChannels"] = std::to_string(p.p2p.nChannels);
    args["peer"] = std::to_string(p.p2p.peer);

    common::print_start(p.p2p.func, "P2P", &p, file, args);
}

inline void write_end(const P2P &p, FILE *file) {
    common::print_end("P2P", "P2P", &p, file);
}

inline void write(const P2P *event, FILE *file) {
    write_start(*event, file);

    for (const auto *child : event->children) {
        write_event(child, file);
    }

    write_end(*event, file);
}

} // namespace ncclsee::v4::tracer::p2p
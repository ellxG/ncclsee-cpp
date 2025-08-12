#pragma once

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

namespace ncclsee::v4::tracer::collective {

inline void write_start(const Collective &c, FILE *file) {
    std::map<std::string, std::string> args;
    args["algo"] = c.coll.algo;
    args["count"] = std::to_string(c.coll.count);
    args["datatype"] = c.coll.datatype;
    // args["func"] = c.coll.func;
    args["nChannels"] = std::to_string(c.coll.nChannels);
    args["nWarps"] = std::to_string(c.coll.nWarps);
    args["protocol"] = c.coll.proto;
    args["seqNumber"] = std::to_string(c.coll.seqNumber);
    // args["sendBuff"] = std::to_string(c.coll.sendBuff);
    // args["recvBuff"] = std::to_string(c.coll.recvBuff);

    common::print_start(c.coll.func, "COLL", &c, file, args);
}

inline void write_end(const Collective &c, FILE *file) {
    common::print_end(c.coll.func, "COLL", &c, file);
}

inline void write(const Collective *c, FILE *file) {
    write_start(*c, file);

    for (const auto *child : c->children) {
        write_event(child, file);
    }

    write_end(*c, file);
}

} // namespace ncclsee::v4::tracer::collective
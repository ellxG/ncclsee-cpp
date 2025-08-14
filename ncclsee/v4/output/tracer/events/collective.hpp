#pragma once

#include <nlohmann/json.hpp>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

namespace ncclsee::v4::tracer::collective {

inline void write(const Collective *c, FILE *file) {
    nlohmann::json args = {
        {"algo", c->coll.algo},
        {"count", c->coll.count},
        {"datatype", c->coll.datatype},
        // {"func", c->coll.func},
        {"nChannels", c->coll.nChannels},
        {"nWarps", c->coll.nWarps},
        {"protocol", c->coll.proto},
        {"seqNumber", c->coll.seqNumber},
        // {"sendBuff", std::to_string(c->coll.sendBuff)},
        // {"recvBuff", std::to_string(c->coll.recvBuff)}
    };

    common::write(c->coll.func, "COLL", c, file, args);

    for (const auto *child : c->children) {
        write_event(child, file);
    }
}

} // namespace ncclsee::v4::tracer::collective
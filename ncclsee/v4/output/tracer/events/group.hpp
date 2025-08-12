#pragma once

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/tracer.hpp"
#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer::group {

inline void write_start(const Group &g, FILE *file) {
    common::print_start("Group", "GROUP", &g, file);
}

inline void write_end(const Group &g, FILE *file) {
    common::print_end("Group", "GROUP", &g, file);
}

inline void write(const Group *g, FILE *file) {
    write_start(*g, file);

    for (const auto *child : g->children) {
        write_event(child, file);
    }

    write_end(*g, file);
}
} // namespace ncclsee::v4::tracer::group
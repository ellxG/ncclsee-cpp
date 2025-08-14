#pragma once

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

namespace ncclsee::v4::tracer::group {

inline void write(const Group *g, FILE *file) {
    common::write("Group", "GROUP", g, file, {});

    for (const auto *child : g->children) {
        write_event(child, file);
    }
}

} // namespace ncclsee::v4::tracer::group
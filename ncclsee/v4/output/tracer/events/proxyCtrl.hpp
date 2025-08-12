#pragma once

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer::proxyCtrl {

inline void write_start(const ProxyCtrl &ctrl, FILE *file) {
    common::print_start("ProxyCtrl", "PROXY_CTRL", &ctrl, file);
}

inline void write_end(const ProxyCtrl &ctrl, FILE *file) {
    common::print_end("ProxyCtrl", "PROXY_CTRL", &ctrl, file);
}

inline void write(const ProxyCtrl *event, FILE *file) {
    write_start(*event, file);
    // ProxyCtrl should have no children
    write_end(*event, file);
}

} // namespace ncclsee::v4::tracer::proxyCtrl
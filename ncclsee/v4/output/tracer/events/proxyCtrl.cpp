#pragma once

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer::proxyCtrl {

inline void write(const ProxyCtrl *event, FILE *file) {
    common::write("ProxyCtrl", "PROXY_CTRL", event, file, {});
}

} // namespace ncclsee::v4::tracer::proxyCtrl
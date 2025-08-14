#include "ncclsee/v4/output/tracer/tracer.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer {

void Tracer::write(const ProxyCtrl *event, FILE *file) const {
    common::write("ProxyCtrl", "PROXY_CTRL", event, file, {});
}

} // namespace ncclsee::v4::tracer
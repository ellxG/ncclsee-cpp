#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const ProxyCtrl *event, FILE *file) const {
    write_common("ProxyCtrl",
      "PROXY_CTRL",
      event,
      file,
    {},
    utils::gettid() * 1000);
}

} // namespace ncclsee::core::tracer
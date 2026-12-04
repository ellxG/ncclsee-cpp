#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const ProxyStep *event, FILE *file) const {
    const nlohmann::json args = {{"step", event->proxyStep.step}};

    write_common("ProxyStep",
      "PROXY_STEP",
      event,
      file,
      args,
      utils::gettid() * 100);

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::core::tracer
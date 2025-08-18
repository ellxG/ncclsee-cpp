#include "ncclsee/v4/output/tracer/tracer.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer {

void Tracer::write(const ProxyStep *event, FILE *file) const {
    const nlohmann::json args = {{"step", event->proxyStep.step}};

    common::write("ProxyStep", "PROXY_STEP", event, file, args);

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::v4::tracer
#include "ncclsee/v4/output/tracer/tracer.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer {

void Tracer::write(const ProxyOp *event, FILE *file) const {
    const nlohmann::json args = {
        {"channelId", event->proxyOp.channelId},
        {"chunkSize", event->proxyOp.chunkSize},
        {"isSend", event->proxyOp.isSend ? "true" : "false"},
        {"nSteps", event->proxyOp.nSteps},
        {"peer", event->proxyOp.peer}};

    common::write("ProxyOp", "PROXY_OP", event, file, args);

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::v4::tracer
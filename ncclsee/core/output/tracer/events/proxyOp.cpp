#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const ProxyOp *event, FILE *file) const {
    const nlohmann::json args = {
        {"channelId", event->proxyOp.channelId},
        {"chunkSize", event->proxyOp.chunkSize},
        {"isSend", event->proxyOp.isSend ? "true" : "false"},
        {"nSteps", event->proxyOp.nSteps},
        {"peer", event->proxyOp.peer}};

    write_common("ProxyOp",
      "PROXY_OP",
      event,
      file,
      args,
      utils::gettid() * 1000);

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::core::tracer
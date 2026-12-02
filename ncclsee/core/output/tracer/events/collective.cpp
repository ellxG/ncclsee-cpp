#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const Collective *event, FILE *file) const {
    const nlohmann::json args = {
        {"algo", event->coll.algo},
        {"count", event->coll.count},
        {"datatype", event->coll.datatype},
        // {"func", c->coll.func},
        {"nChannels", event->coll.nChannels},
        {"nWarps", event->coll.nWarps},
        {"protocol", event->coll.proto},
        {"seqNumber", event->coll.seqNumber},
        // {"sendBuff", std::to_string(c->coll.sendBuff)},
        // {"recvBuff", std::to_string(c->coll.recvBuff)}
    };

    write_common(
      event->coll.func,
      "COLL",
      event,
      file,
      args,
      utils::gettid() * 1000);

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::core::tracer
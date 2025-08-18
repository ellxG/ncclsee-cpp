#include "ncclsee/v4/output/tracer/tracer.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer {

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

    common::write(event->coll.func, "COLL", event, file, args);

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::v4::tracer
#include "ncclsee/v4/output/tracer/tracer.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer {

void Tracer::write(const P2P *event, FILE *file) const {
    const nlohmann::json args = {{"func", event->p2p.func},
                                 {"count", event->p2p.count},
                                 {"datatype", event->p2p.datatype},
                                 {"nChannels", event->p2p.nChannels},
                                 {"peer", event->p2p.peer}};

    common::write("P2P", "P2P", event, file, args);

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::v4::tracer
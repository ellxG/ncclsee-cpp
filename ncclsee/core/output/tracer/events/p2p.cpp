#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const P2P *event, FILE *file) const {
    const nlohmann::json args = {{"func", event->p2p.func},
                                 {"count", event->p2p.count},
                                 {"datatype", event->p2p.datatype},
                                 {"nChannels", event->p2p.nChannels},
                                 {"peer", event->p2p.peer}};

    write_common("P2P",
      "P2P",
      event,
      file,
      args,
      utils::gettid() * 1000);

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::core::tracer
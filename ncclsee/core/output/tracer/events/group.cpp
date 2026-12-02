#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const Group *event, FILE *file) const {
    write_common(
      "Group",
      "GROUP",
      event,
      file,
      {},
      utils::gettid() * 1000);

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::core::tracer
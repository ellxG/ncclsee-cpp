#include "ncclsee/v4/output/tracer/tracer.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer {

void Tracer::write(const Group *event, FILE *file) const {
    common::write("Group", "GROUP", event, file, {});

    for (const auto &child : event->children) {
        write(child.get(), file);
    }
}

} // namespace ncclsee::v4::tracer
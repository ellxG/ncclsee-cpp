#include "ncclsee/v4/events/event.hpp"
#include "ncclsee/v4/events/context.hpp"

namespace ncclsee::v4 {

EventBase::EventBase(ncclProfilerEventDescr_v4_t &descr, Context *ctx)
    : ncclProfilerEventDescr_v4_t(descr), ctx(ctx) {
    auto parent = static_cast<EventBase *>(this->parentObj);

    operation_id = parentObj ? parent->operation_id : ctx->next_operation_id();

    if (parent) {
        parent->children.insert(this);
    }

    start = time_point_t::clock::now();
}

} // namespace ncclsee::v4

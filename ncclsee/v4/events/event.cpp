#include "ncclsee/v4/events/event.hpp"

#include <range/v3/view/filter.hpp>

#include "ncclsee/v4/events/context.hpp"

namespace ncclsee::v4 {

EventBase::EventBase(const ncclProfilerEventDescr_v4_t &descr, Context *ctx)
    : ncclProfilerEventDescr_v4_t(descr), ctx(ctx) {
    auto parent = static_cast<EventBase *>(this->parentObj);

    operation_id = parentObj ? parent->operation_id : ctx->next_operation_id();
    event_id = ctx->next_event_id(type);

    start = time_point_t::clock::now();
}

auto Collective::is_complete() const -> bool {
    // A collective operation should have at least nChannel kernels finished
    // The rest of the children should also be complete
    std::size_t n_kernels_finished = 0;
    for (const auto &child : children) {
        if (not child->is_complete()) {
            return false;
        }
        if (child->type == ncclProfileKernelCh) {
            n_kernels_finished++;
        }
    }
    return n_kernels_finished >= coll.nChannels;
}

auto Collective::runtime() const -> double {
    if (not is_complete()) {
        return 0.0;
    }

    // For collective operations, the runtime is defined as the time to
    // launch the kernels plus the time taken by the kernels to execute.
    const auto rt_coll =
        std::chrono::duration<double>(this->stop - start).count();

    auto min_kernel_start = std::numeric_limits<uint64_t>::max();
    auto max_kernel_end = std::numeric_limits<uint64_t>::min();

    const auto is_children = [](const auto &c) {
        return c->type == ncclProfileKernelCh;
    };

    for (const auto &child_ptr :
         children | ranges::views::filter(is_children)) {
        auto *kernel = dynamic_cast<KernelCh *>(child_ptr.get());
        min_kernel_start = std::min(min_kernel_start, kernel->ptimer_start);
        max_kernel_end = std::max(max_kernel_end, kernel->ptimer_stop);
    }

    if (std::cmp_greater(min_kernel_start, max_kernel_end)) {
        logger::warn("Found kernel timers are inconsistent for collective "
                     "(rank: {}, op. id: {}) (min_kernel_start > "
                     "max_kernel_stop): {} > {}",
                     rank, operation_id, min_kernel_start, max_kernel_end);
        return rt_coll;
    }

    const auto rt_kernels =
        utils::ptimers_to_secs(min_kernel_start, max_kernel_end);

    return rt_coll + rt_kernels;
}

} // namespace ncclsee::v4

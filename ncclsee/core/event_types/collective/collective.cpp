#include <ranges>

#include "nccl/profiler.h"
#include "ncclsee/core/event_types/collective/collective.hpp"

#include "ncclsee/core/event_types/kernel_ch/kernel_ch.hpp"

namespace ncclsee::core {

auto Collective::is_complete() const -> bool {
  // A collective operation should have at least nChannel kernels finished
  // The rest of the children should also be complete
  std::size_t n_kernels_finished = 0;
  for (const auto& child : children) {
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
  const auto rt_coll = std::chrono::duration<double>(this->watch.stop_time - watch.start_time).count();

  auto min_kernel_start = std::numeric_limits<uint64_t>::max();
  auto max_kernel_end = std::numeric_limits<uint64_t>::min();

  const auto is_children = [](const auto& c) { return c->type == ncclProfileKernelCh; };

  for (const auto& child_ptr : children | std::ranges::views::filter(is_children)) {
    const auto* kernel = static_cast<KernelCh*>(child_ptr.get());   // static is safe here (logic)
    min_kernel_start = std::min(min_kernel_start, kernel->ptimer_start);
    max_kernel_end = std::max(max_kernel_end, kernel->ptimer_stop);
  }

  if (std::cmp_greater(min_kernel_start, max_kernel_end)) {
    NCCLSEE_LOG_WARN("Found kernel timers are inconsistent for collective "
                 "(rank: {}, op. id: {}) (min_kernel_start > "
                 "max_kernel_stop): {} > {}",
                 rank, global_id, min_kernel_start, max_kernel_end);
    return rt_coll;
  }

  const auto rt_kernels = utils::ptimers_to_secs(min_kernel_start, max_kernel_end);

  return rt_coll + rt_kernels;
}
} //namespace ncclsee::core

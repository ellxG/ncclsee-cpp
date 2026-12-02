#include <ranges>

#include "nccl/profiler.h"

#include "ncclsee/core/event_types/ce_coll/ce_coll.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch.hpp"

namespace ncclsee::core {

auto CeCollective::runtime() const -> double {
  // CeCollectives do sync before being stopped, so simple start- stop should give accurate
  // timings(?) TODO To get pure runtime of data movement track stop of first sync and start of
  // second sync (?)
  if (this->watch.stop_time == time_point_t()) { // not stopped yet
    return 0.0;
  }

  return std::chrono::duration<double>(this->watch.stop_time - watch.start_time).count();
}

// Optional but highly recommended for CE profiling: Compute the overlap efficiency TODO
/*
auto CeCollective::overlap_efficiency() const -> double {
  if (not is_complete()) {
      return 0.0;
  }

  // Hardware execution time vs Software stalling time
  const double hardware_transfer_time = runtime() - std::chrono::duration<double>(stop -
start).count();

  const auto is_sync = [](const auto &c) { return c->type == ncclProfileCeCollSync; };
  double host_wait_time = 0.0;

  for (const auto &child_ptr : children | ranges::views::filter(is_sync)) {
      host_wait_time += child_ptr->duration();
  }

  if (hardware_transfer_time <= 0.0) return 0.0;

  // 1.0 means perfectly hidden behind compute, 0.0 means the CPU/GPU stalled entirely
  return std::max(0.0, (hardware_transfer_time - host_wait_time) / hardware_transfer_time);
}
*/
} //namespace ncclsee::core

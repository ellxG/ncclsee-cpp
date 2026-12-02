#pragma once

#include "ncclsee/core/event_types/base/event_base.hpp"
#include "ncclsee/core/version.hpp"
#include "ncclsee/utils/utils.hpp"

namespace ncclsee::core {
struct KernelCh final : EventBase {
  KernelCh() = delete;

  // 1 ptimer cycle = 1 ns
  uint64_t ptimer_start;
  uint64_t ptimer_stop;

  KernelCh(EventDescr_t& descr, id_t event_id, [[maybe_unused]] std::atomic<id_t>& global_id_ref, Stopwatch watch)
      : EventBase(descr, event_id, global_id_ref, watch), ptimer_start(descr.kernelCh.pTimer), ptimer_stop(0) {}

  [[nodiscard]] auto effective_start() const -> time_point_t override {
    // Kernel start time is based on a GPU timer (pTimer), which has an
    // offset from the CPU clock. We would need to adjust the start time
    // accordingly (very hard with us precision).
    // Therefore, we simply assume the start time to be the parent's finish
    // time (as the parent finishes when the kernel is queued).
    return static_cast<EventBase*>(parentObj)->watch.stop_time;
  }

  [[nodiscard]] auto effective_stop() const -> time_point_t override {
    return effective_start() + std::chrono::nanoseconds(ptimer_stop - ptimer_start);
  }

  [[nodiscard]] double runtime() const override {
    if (std::cmp_equal(ptimer_stop, 0)) {
      return 0.0; // Event has not stopped yet
    }
    if (ptimer_stop < ptimer_start) {
      NCCLSEE_LOG_WARN("KernelCh event has invalid ptimer values: start = "
                   "{}, stop = {}",
                   ptimer_start, ptimer_stop);
      // if there is a problem with ptimer values
      // fallback to CPU timers (imprecise, but better than nothing)
      return duration();
    }
    return utils::ptimers_to_secs(ptimer_start, ptimer_stop);
  }
};
} // namespace ncclsee::core

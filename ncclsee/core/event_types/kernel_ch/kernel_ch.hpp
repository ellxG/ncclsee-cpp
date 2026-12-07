#pragma once

#include <atomic>

#include "ncclsee/core/event_types/base/event_base.hpp"
#include "ncclsee/core/version.hpp"

namespace ncclsee::core {
struct KernelCh final : EventBase {
  KernelCh() = delete;

  // 1 ptimer cycle = 1 ns
  uint64_t ptimer_start;
  uint64_t ptimer_stop;

  KernelCh(EventDescr_t& descr, id_t event_id,
    [[maybe_unused]] std::atomic<id_t>& global_id_ref, uint64_t start_time)
      : EventBase(descr, event_id, global_id_ref, start_time),
        ptimer_start(descr.kernelCh.pTimer),
        ptimer_stop(0) {}

  [[nodiscard]] auto effective_start() const -> uint64_t override {
    // Kernel start time is based on a GPU timer (pTimer), which has an
    // offset from the CPU clock. We would need to adjust the start time
    // accordingly (very hard with us precision).
    // Therefore, we simply assume the start time to be the parent's finish
    // time (as the parent finishes when the kernel is queued).
    // TODO: If API v8 and GpuCpuClock sync active, this should be just ptimer_start
    return static_cast<EventBase*>(parentObj)->stop_time;
  }

  [[nodiscard]] auto effective_stop() const -> uint64_t override {
    return effective_start() + ptimer_stop - ptimer_start;
  }

  [[nodiscard]] uint64_t runtime() const override {
    if (ptimer_stop == 0) {
      return 0; // Event has not stopped yet
    }
    if (ptimer_stop < ptimer_start) {
      NCCLSEE_LOG_WARN("KernelCh event has invalid ptimer values: start = "
                   "{}, stop = {}",
                   ptimer_start, ptimer_stop);
      // if there is a problem with ptimer values
      // fallback to CPU timers (imprecise, but better than nothing)
      // TODO: The CPU fallback is bad especially in newer NCCL version or v8 API -> fallback to 1
      return 1;
    }
    return ptimer_stop - ptimer_start;
  }

  //For Kernel events, CPU timestamps are meaningless -> duration == GPU runtime
  [[nodiscard]] uint64_t duration_ns() const override {
    return runtime();
  }
};
} // namespace ncclsee::core

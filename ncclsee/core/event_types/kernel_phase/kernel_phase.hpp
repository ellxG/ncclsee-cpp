#pragma once

#include "ncclsee/core/event_types/base/event_base.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch.hpp"
#include "ncclsee/core/version.hpp"

namespace ncclsee::core {
struct KernelPhase final : EventBase {
  KernelPhase() = delete;

  // 1 ptimer cycle = 1 ns
  uint64_t ptimer_start; // timer start comes from kernelPhase
  uint64_t ptimer_stop;
  uint8_t phaseId;

  template <typename Descr = EventDescr_t>
  KernelPhase(Descr& descr, id_t event_id, [[maybe_unused]] std::atomic<id_t>& global_id_ref,
              uint64_t start_time)
      : EventBase(descr, event_id, global_id_ref, start_time), ptimer_start(0), ptimer_stop(0),
        phaseId(0) {
    if constexpr (HasKernelPhase<Descr>) {
      ptimer_start = descr.kernelPhase.pTimer;
      phaseId = descr.kernelPhase.phaseId;
    }
  }

  [[nodiscard]] auto effective_start() const -> uint64_t override {
    if (phaseId == 0) { // first Phase takes same start as parent KernelCh
      return static_cast<core::KernelCh*>(parentObj)->effective_start();
    }
    // other phase take parent KernelCh start + GPU time diff
    return static_cast<core::KernelCh*>(parentObj)->effective_start() +
           ptimer_start - static_cast<core::KernelCh*>(parentObj)->ptimer_start;
  }

  [[nodiscard]] auto effective_stop() const -> uint64_t override {
    return effective_start() + ptimer_stop - ptimer_start;
  }

  [[nodiscard]] uint64_t runtime() const override {
    if (std::cmp_equal(ptimer_stop, 0)) {
      return 0.0; // Event has not stopped yet
    }
    if (ptimer_stop < ptimer_start) {
      NCCLSEE_LOG_WARN("KernelPhase event has invalid ptimer values: start = "
                   "{}, stop = {}",
                   ptimer_start, ptimer_stop);
      // Same as KernelCh runtime(), CPU time is meaningless
      return 1;
    }
    return ptimer_stop - ptimer_start;
  }

  //For Kernel events, CPU timestamps are meaningless -> duration == GPU runtime
  [[nodiscard]] uint64_t duration_ns() const override {
    return runtime();
  }

  [[nodiscard]] auto is_complete() const -> bool override {
    if (std::cmp_equal(ptimer_stop, 0)) {
      return false;
    }
    return true; // if stop was set, assume complete (event record sets stop timer)
  }
};
} //namespace ncclsee::core

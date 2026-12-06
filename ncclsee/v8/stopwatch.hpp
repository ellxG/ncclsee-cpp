#pragma once

#include "nccl/profiler.h"

#include "ncclsee/utils/types.hpp"
#include "ncclsee/core/stopwatch_interface.hpp"

namespace ncclsee::v8::watch {

struct Stopwatch final : core::watch::StopwatchInterface {
private:
  static constexpr uint64_t Unset = 0;

  uint64_t start_time;
  uint64_t stop_time;
  bool stopped;

public:
  Stopwatch()= delete;
  Stopwatch(const ncclProfilerEventDescr_t& descr) noexcept
      : start_time(descr.tsCpu), stop_time(Unset), stopped(false) {}

  void set_stop(const ncclProfilerEventDescr_t& descr) noexcept {
    stop_time = descr.tsCpu;
    stopped = true;
  }

  [[nodiscard]] uint64_t get_stop() const noexcept override {
    return stop_time;
  }

  [[nodiscard]] uint64_t get_start() const noexcept override {
    return start_time;
  }

  [[nodiscard]] bool is_stopped() const noexcept override{
    return stopped;
  }

  [[nodiscard]] uint64_t duration_ns() const noexcept override {
    if (!is_stopped()) {
      return 0;
    }
    return stop_time - start_time;
  }
};

} // namespace ncclsee::core
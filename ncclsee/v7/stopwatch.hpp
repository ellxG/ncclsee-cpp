#pragma once

#include <chrono>

#include "ncclsee/utils/types.hpp"
#include "ncclsee/core/stopwatch_interface.hpp"

namespace ncclsee::v7::watch{

struct Stopwatch final : core::watch::StopwatchInterface{
private:
  static constexpr time_point_t Unset = time_point_t::min();

  time_point_t start_time;
  time_point_t stop_time;

public:
  Stopwatch() noexcept
      : start_time(time_point_t::clock::now()), stop_time(Unset) {}

  void set_stop() noexcept {
    stop_time = time_point_t::clock::now();
  }

  [[nodiscard]] uint64_t get_stop() const noexcept override {
    return stop_time.time_since_epoch().count();
  }

  [[nodiscard]] uint64_t get_start() const noexcept override {
    return start_time.time_since_epoch().count();
  }

  [[nodiscard]] bool is_stopped() const noexcept override{
    return stop_time != Unset;
  }

  [[nodiscard]] uint64_t duration_ns() const noexcept override {
    if (!is_stopped()) {
      return 0;
    }
    return std::chrono::duration<uint64_t, std::nano>(stop_time - start_time).count();
  }
};

} // namespace ncclsee::core
#pragma once

#include <chrono>

#include "ncclsee/utils/types.hpp"

namespace ncclsee::core {

struct Stopwatch {
  static constexpr time_point_t Unset = time_point_t::min();

  time_point_t start_time;
  time_point_t stop_time;

  Stopwatch() noexcept
      : start_time(time_point_t::clock::now()), stop_time(Unset) {}

  void stop() noexcept {
    stop_time = time_point_t::clock::now();
  }

  [[nodiscard]] bool is_stopped() const noexcept {
    return stop_time != Unset;
  }

  [[nodiscard]] double duration() const noexcept {
    if (!is_stopped()) {
      return 0.0;
    }
    return std::chrono::duration<double>(stop_time - start_time).count();
  }
};

} // namespace ncclsee::core
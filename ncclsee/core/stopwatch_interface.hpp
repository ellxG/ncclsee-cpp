#pragma once

namespace ncclsee::core::watch {

struct StopwatchInterface {
  virtual ~StopwatchInterface()= default;
  StopwatchInterface()= default;

  [[nodiscard]] uint64_t virtual get_stop() const =0;
  [[nodiscard]] uint64_t virtual get_start() const =0;
  [[nodiscard]] bool virtual is_stopped() const =0;
  [[nodiscard]] uint64_t virtual duration_ns() const =0;
};

} // namespace ncclsee::core
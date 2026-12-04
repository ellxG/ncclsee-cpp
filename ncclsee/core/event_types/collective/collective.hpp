#pragma once

#include "ncclsee/core/event_types/base/event_base.hpp"

namespace ncclsee::core {
struct Collective final : EventBase {
  using EventBase::EventBase;

  [[nodiscard]] auto is_complete() const -> bool override;
  [[nodiscard]] auto runtime() const -> uint64_t override;
};

} // ncclsee::core

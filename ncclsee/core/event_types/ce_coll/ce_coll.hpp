#pragma once

#include "ncclsee/core/event_types/base/event_base.hpp"


namespace ncclsee::core {

struct CeCollective final : EventBase {
  using EventBase::EventBase;

  [[nodiscard]] auto runtime() const -> uint64_t override;
};

} // ncclsee::core

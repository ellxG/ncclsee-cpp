#pragma once

#include "ncclsee/core/event_types/base/event_base.hpp"


namespace ncclsee::core {


//FIXME: This currently just tracks the enqueuing time, which is meaningless
struct CeCollective final : EventBase {
  using EventBase::EventBase;

  [[nodiscard]] auto runtime() const -> uint64_t override;
};

} // ncclsee::core

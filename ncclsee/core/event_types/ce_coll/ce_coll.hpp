#pragma once

#include "ncclsee/core/event_types/base/event_base.hpp"


namespace ncclsee::core {

struct CeCollective final : EventBase {
  using EventBase::EventBase;

  [[nodiscard]] auto runtime() const -> double override;
};

} // ncclsee::core

#pragma once

#include "ncclsee/core/event_types/event_base.hpp"

namespace ncclsee::core {

struct Group final : EventBase {
  using EventBase::EventBase;
};

} // ncclsee::core

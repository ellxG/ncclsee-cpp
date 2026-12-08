#pragma once

#include "ncclsee/core/event_types/event_base.hpp"

namespace ncclsee::core {

struct P2P final : EventBase {
  using EventBase::EventBase;
};

} // ncclsee::core

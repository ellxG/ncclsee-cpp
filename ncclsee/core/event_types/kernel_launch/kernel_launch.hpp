#pragma once

#include "ncclsee/core/event_types/event_base.hpp"

namespace ncclsee::core {

struct KernelLaunch final : EventBase {
  using EventBase::EventBase;
};

} // namespace ncclsee::core

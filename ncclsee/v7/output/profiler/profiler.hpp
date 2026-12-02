#pragma once

#include "ncclsee/core/output/profiler/profiler.hpp"
#include "ncclsee/core/event_types/base/event_base.hpp"

namespace ncclsee::v7::profiler {

class Profiler final : public core::profiler::Profiler {
public:
  using core::profiler::Profiler::Profiler; //use constructor of the core class
  using core::profiler::Profiler::add_entry;

  void add_entry(const core::EventBase* event);
};

}  // namespace ncclsee::v7::profiler


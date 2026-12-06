#pragma once

#include <nlohmann/json.hpp>
#include <utility>

#include "ncclsee/utils/types.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/v7/event_types/kernel_phase/kernel_phase.hpp"

namespace ncclsee::v7::tracer {

class Tracer : core::tracer::Tracer {
public:
  using core::tracer::Tracer::Tracer;
  using core::tracer::Tracer::write;

  void write(const core::EventBase* event, FILE* file) const override;
  void write(const KernelPhase* event, FILE* file) const;
};

} // namespace ncclsee::v7::tracer
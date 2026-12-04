#pragma once

#include "ncclsee/core/context.hpp"
#include "ncclsee/v7/event_types/kernel_phase/kernel_phase.hpp"

namespace ncclsee::v7 {

struct Context : core::Context {
  core::EventRegistry<KernelPhase> kernelPhaseFactory;

  Context(Metadata info)
  : core::Context(info),
    kernelPhaseFactory(next_op_id, printer)
  {}

};

}
#pragma once

#include <atomic>
#include <memory>

#include "ncclsee/core/output/output.hpp"
#include "ncclsee/core/output/printer.hpp"

#include "ncclsee/core/event_factory.hpp"
#include "ncclsee/core/event_registry.hpp"

#include "ncclsee/core/event_types/ce_coll/ce_coll.hpp"
#include "ncclsee/core/event_types/collective/collective.hpp"
#include "ncclsee/core/event_types/group/group.hpp"
#include "ncclsee/core/event_types/p2p/p2p.hpp"
#include "ncclsee/core/event_types/proxy/proxy_ctrl.hpp"

#include "ncclsee/core/event_types/kernel_ch/kernel_ch.hpp"
#include "ncclsee/core/event_types/proxy/proxy_op.hpp"
#include "ncclsee/core/event_types/proxy/proxy_step.hpp"
#include "ncclsee/core/event_types/kernel_phase/kernel_phase.hpp"

namespace ncclsee::core {
struct Context {
  Metadata info;
  output::Printer printer;

  std::atomic<id_t> next_op_id{0}; // Next operation ID to assign

  // TODO: dont allocate unusable buffers (?) (e.g. v4 cant use CeCollectives anyways)
  // Registries use a pre-allocated pool
  EventRegistry<Group> groupFactory;
  EventRegistry<Collective> collFactory;
  EventRegistry<P2P> p2pFactory;
  EventRegistry<ProxyCtrl> proxyCtrlFactory;
  EventRegistry<CeCollective> CeCollFactory;

  // Factories allocate heap
  EventFactory<KernelCh> kernelChFactory;  //TODO do atomics even make sense for KernelCH?
  EventFactory<ProxyStep> proxyStepFactory;
  EventFactory<ProxyOp> proxyOpFactory;
  EventFactory<KernelPhase> kernelPhaseFactory;

  //TODO: Net events

  Context(Metadata info)
  : info(info),
    printer(info,
            output::json_file_path_ID(info.commId),
            output::csv_file_path_ID(info.commId)),
    groupFactory(next_op_id, printer),
    collFactory(next_op_id, printer),
    p2pFactory(next_op_id, printer),
    proxyCtrlFactory(next_op_id, printer),
    CeCollFactory(next_op_id, printer),

    kernelChFactory(next_op_id),
    proxyStepFactory(next_op_id),
    proxyOpFactory(next_op_id),
    kernelPhaseFactory(next_op_id)
 {}

  auto next_operation_id() { return next_op_id.fetch_add(1, std::memory_order_relaxed); }
};

} // namespace ncclsee::core
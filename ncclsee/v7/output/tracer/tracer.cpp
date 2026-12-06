#include "ncclsee/utils/logger.hpp"

#include "ncclsee/v7/output/tracer/tracer.hpp"
#include "ncclsee/v7/event_types/kernel_phase/kernel_phase.hpp"

namespace ncclsee::v7::tracer {

void Tracer::write(const core::EventBase* event, FILE* file) const {
  NCCLSEE_LOG_TRACE("Writing event of type: {}", core::type_to_str(event->type));
  switch (event->type) {
    case ncclProfileGroup:
      write(dynamic_cast<const core::Group*>(event), file);
      break;
    case ncclProfileColl:
      write(dynamic_cast<const core::Collective*>(event), file);
      break;
    case ncclProfileP2p:
      write(dynamic_cast<const core::P2P*>(event), file);
      break;
    case ncclProfileProxyOp:
      write(dynamic_cast<const core::ProxyOp*>(event), file);
      break;
    case ncclProfileProxyStep:
      write(dynamic_cast<const core::ProxyStep*>(event), file);
      break;
    case ncclProfileProxyCtrl:
      write(dynamic_cast<const core::ProxyCtrl*>(event), file);
      break;
    case ncclProfileKernelCh:
      write(dynamic_cast<const core::KernelCh*>(event), file);
      break;
    case ncclProfileKernelPhase:
      write(dynamic_cast<const v7::KernelPhase*>(event), file);
      break;
    default:
      NCCLSEE_LOG_WARN("Event type {} not recognized or not implemented yet", event->type);
  }
}

} // namespace ncclsee::v7::tracer
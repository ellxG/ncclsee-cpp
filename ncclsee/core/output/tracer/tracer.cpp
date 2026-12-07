#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/utils/logger.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const EventBase* event, FILE* file) const {
  NCCLSEE_LOG_TRACE("Writing event of type: {}", type_to_str(event->type));
  switch (event->type) {
    case ncclProfileGroup:
      write(dynamic_cast<const Group*>(event), file);
      break;
    case ncclProfileColl:
      write(dynamic_cast<const Collective*>(event), file);
      break;
    case ncclProfileP2p:
      write(dynamic_cast<const P2P*>(event), file);
      break;
    case ncclProfileProxyOp:
      write(dynamic_cast<const ProxyOp*>(event), file);
      break;
    case ncclProfileProxyStep:
      write(dynamic_cast<const ProxyStep*>(event), file);
      break;
    case ncclProfileProxyCtrl:
      write(dynamic_cast<const ProxyCtrl*>(event), file);
      break;
    case ncclProfileKernelCh:
      write(dynamic_cast<const KernelCh*>(event), file);
      break;
    case ncclProfileKernelPhase:
      write(dynamic_cast<const KernelPhase*>(event), file);
      break;
    default:
      NCCLSEE_LOG_WARN("Event type {} not recognized or not implemented yet", event->type);
  }
}


} // namespace ncclsee::core::tracer
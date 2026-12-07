#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/utils/logger.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const EventBase* event, FILE* file) const {
  NCCLSEE_LOG_TRACE("Writing event of type: {}", type_to_str(event->type));
  // static_cast is safe here (logic)
  switch (static_cast<uint64_t>(event->type)) {
    case ncclProfileGroup:
      write(static_cast<const Group*>(event), file);
      break;
    case ncclProfileColl:
      write(static_cast<const Collective*>(event), file);
      break;
    case ncclProfileP2p:
      write(static_cast<const P2P*>(event), file);
      break;
    case ncclProfileProxyOp:
      write(static_cast<const ProxyOp*>(event), file);
      break;
    case ncclProfileProxyStep:
      write(static_cast<const ProxyStep*>(event), file);
      break;
    case ncclProfileProxyCtrl:
      write(static_cast<const ProxyCtrl*>(event), file);
      break;
    case ncclProfileKernelCh:
      write(static_cast<const KernelCh*>(event), file);
      break;
    case ncclProfileKernelPhase:
      write(static_cast<const KernelPhase*>(event), file);
      break;
    default:
      NCCLSEE_LOG_WARN("Event type {} not recognized or not implemented yet", event->type);
  }
}


} // namespace ncclsee::core::tracer
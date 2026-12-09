#include "ncclsee/core/output/tracer/tracer.hpp"

#include "ncclsee/core/event_types/ce_coll/ce_coll.hpp"
#include "ncclsee/utils/logger.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const EventBase* event, FILE* file) const {
  NCCLSEE_LOG_TRACE("Writing event of type: {}", type_to_str(event->type));
  // static_cast is safe here (logic)
  switch (static_cast<uint64_t>(event->type)) {
    case ncclProfileGroupApi:
      write(static_cast<const GroupApi*>(event), file);
      break;
    case ncclProfileCollApi:
      write(static_cast<const CollApi*>(event), file);
      break;
    case ncclProfileP2pApi:
      write(static_cast<const P2PApi*>(event), file);
      break;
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
    case ncclProfileKernelLaunch:
      write(static_cast<const KernelLaunch*>(event), file);
      break;
    case ncclProfileCeColl:
      write(static_cast<const CeCollective*>(event), file);
      break;
    case ncclProfileKernelPhase:
      write(static_cast<const KernelPhase*>(event), file);
      break;
    default:
      NCCLSEE_LOG_WARN("Event type {} not recognized or not implemented yet", event->type);
  }
}


} // namespace ncclsee::core::tracer
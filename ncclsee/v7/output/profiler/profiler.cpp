#include "ncclsee/v7/output/profiler/profiler.hpp"

namespace ncclsee::v7::profiler {

void Profiler::add_entry(const core::EventBase* event) const {
  switch (event->type) {
    case ncclProfileGroup:
      add_entry(dynamic_cast<const core::Group*>(event));
      break;
    case ncclProfileColl:
      add_entry(dynamic_cast<const core::Collective*>(event));
      break;
    case ncclProfileP2p:
      add_entry(dynamic_cast<const core::P2P*>(event));
      break;
    case ncclProfileCeColl:
      add_entry(dynamic_cast<const core::CeCollective*>(event));
      break;
    default:

      NCCLSEE_LOG_TRACE("Ignoring event of type {}", core::type_to_str(event->type));
  }
}
}  // namespace ncclsee::v7::profiler
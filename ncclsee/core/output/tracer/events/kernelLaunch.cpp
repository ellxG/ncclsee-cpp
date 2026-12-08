#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const KernelLaunch* event, FILE* file) const {
  write_common(
      "KernelLaunch",
      "KERNEL_LAUNCH",
      event,
      file,
      {},
      utils::gettid() * 100);
}

} // namespace ncclsee::core::tracer

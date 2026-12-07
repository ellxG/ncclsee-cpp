#include <functional>

#include "ncclsee/core/output/tracer/events/common.hpp"
#include "ncclsee/core/output/tracer/tracer.hpp"

namespace ncclsee::core::tracer {
namespace { // translation unit local
const char* phaseToString(const int kernelPhase) {
  switch (kernelPhase) {
    case 0:
      return "initial sync";
    case 1:
      return "compute";
    case 2:
      return "final sync";
    default:
      return "INVALID PHASE";
  }
}

// TODO: Fixed visual traces
int64_t phaseOffsetUs(int phaseId) {
  switch (phaseId) {
    case 0:
      return -1;
    case 2:
      return 1;
    default:
      return 0;
  }
}
} // namespace

void Tracer::write(const KernelPhase* event, FILE* file) const {
  std::invoke([&]<typename T>(const T* e) {   //TODO: concept defined in version.hpp
    if constexpr (HasKernelPhase<T>) {
      nlohmann::json args = {
        {"channelId", e->kernelPhase.channelId},
        {"phaseId", e->kernelPhase.phaseId},
        {"pTimerStart", e->ptimer_start},
        {"pTimerEnd", e->ptimer_stop},
      };

      // Adjacent kernelPhases have the exact same end/start time.
      // Offset by -1/0/+1 us after dividing for better viewer compatibility (e.g., PerfettoUI).
      const int64_t start_us =
          static_cast<int64_t>(align_to_system_clock(e->effective_start()) / 1000ULL) +
          phaseOffsetUs(e->kernelPhase.phaseId);

      const nlohmann::json phase_trace = {
        {"name", phaseToString(e->kernelPhase.phaseId)},
        {"cat", "KERNEL_PHASE"},
        {"ph", "X"},
        {"dur", e->runtime() / 1000ULL},
        {"pid", utils::getpid()},
        {"tid", utils::gettid() * 100 + (e->kernelPhase.channelId * 2) + 1},
        {"ts", start_us},
        {"args", std::move(args)}};

      fprintf(file, "\t%s,\n", phase_trace.dump().c_str());
    }
  }, event);
}

}  // namespace ncclsee::core::tracer
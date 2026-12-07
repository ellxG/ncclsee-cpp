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
  nlohmann::json args = {
    {"channelId", event->kernelPhase.channelId},
    {"phaseId", event->kernelPhase.phaseId},
    {"pTimerStart", event->ptimer_start},
    {"pTimerEnd", event->ptimer_stop},
};

  // Adjacent kernelPhases have the exact same end/start time.
  // Offset by -1/0/+1 us after dividing for better viewer compatibility (e.g., PerfettoUI).
  const int64_t start_us =
      static_cast<int64_t>(align_to_system_clock(event->effective_start()) / 1000ULL) +
      phaseOffsetUs(event->kernelPhase.phaseId);

  const nlohmann::json phase_trace = {
    {"name", phaseToString(event->kernelPhase.phaseId)},
    {"cat", "KERNEL_PHASE"},
    {"ph", "X"},
    {"dur", event->runtime() / 1000ULL},
    {"pid", utils::getpid()},
    {"tid", utils::gettid() * 100 + (event->kernelPhase.channelId * 2) + 1},
    {"args", std::move(args),
     {"ts", start_us}},
};

  fprintf(file, "\t%s,\n", phase_trace.dump().c_str());
}

}  // namespace ncclsee::core::tracer
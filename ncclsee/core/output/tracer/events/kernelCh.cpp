#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const KernelCh *event, FILE *file) const {
    const nlohmann::json args = {
        {"channelId", event->kernelCh.channelId},
        {"pTimerStart", event->ptimer_start},
        {"pTimerEnd", event->ptimer_stop},
    };

    write_common(
      "KernelCh",
      "KERNEL_CH",
      event,
      file,
      args,
      utils::gettid() * 100 + event->kernelCh.channelId * 2);

    // In case of KernelPhase event_types
    for (const auto &child : event->children) {
      write(child.get(), file);
    }
}

} // namespace ncclsee::core::tracer
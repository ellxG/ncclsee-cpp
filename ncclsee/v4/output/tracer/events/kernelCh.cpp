#include "ncclsee/v4/output/tracer/tracer.hpp"

#include "ncclsee/v4/output/tracer/events/common.hpp"

namespace ncclsee::v4::tracer {

void Tracer::write(const KernelCh *event, FILE *file) const {
    const nlohmann::json args = {
        {"channelId", event->kernelCh.channelId},
        {"pTimerStart", event->ptimer_start},
        {"pTimerEnd", event->ptimer_stop},
    };

    common::write("KernelCh", "KERNEL_CH", event, file, args);
}

} // namespace ncclsee::v4::tracer
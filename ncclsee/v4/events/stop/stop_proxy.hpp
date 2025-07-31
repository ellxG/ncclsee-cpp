#pragma once

#include <nccl/profiler.h>

#include "ncclsee/v4/utils/logger.hpp"
#include "ncclsee/v4/utils/utils.hpp"

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::proxy {

namespace details {
inline ncclResult_t event_stop_proxyOp(void *eHandle) {
    logger::debug("Event stop for proxyOp operation");

    auto *event = reinterpret_cast<ProxyOp *>(eHandle);

    event->stop = time_point_t::clock::now(); // Set the stop time

    const auto duration =
        std::chrono::duration<double>(event->stop - event->start).count();

    logger::debug(
        "Event proxyOp stopped (rank: {}, idx: {}, pid: {}, children: {}). "
        "Duration: {} seconds",
        event->rank, event->idx, event->proxyOp.pid, event->children.size(),
        duration);

    event->report_parent();

    return ncclSuccess;
}

inline ncclResult_t event_stop_proxyStep(void *eHandle) {
    logger::debug("Event stop for proxyStep operation");

    auto *event = reinterpret_cast<ProxyStep *>(eHandle);

    event->stop = time_point_t::clock::now(); // Set the stop time

    const auto duration =
        std::chrono::duration<double>(event->stop - event->start).count();

    logger::debug(
        "Event proxyStep stopped (rank: {}, idx: {}, step: {}, children: {}). "
        "Duration: {} seconds",
        event->rank, event->idx, event->proxyStep.step, event->children.size(),
        duration);

    event->report_parent();

    return ncclSuccess;
}

inline ncclResult_t event_stop_proxyCtrl(void *eHandle) {
    logger::debug("Event stop for proxyCtrl operation");

    auto *event = reinterpret_cast<ProxyCtrl *>(eHandle);

    event->stop = time_point_t::clock::now(); // Set the stop time

    const auto duration =
        std::chrono::duration<double>(event->stop - event->start).count();

    logger::debug(
        "Event proxyCtrl stopped (rank: {}, idx: {}). Duration: {} seconds",
        event->rank, event->idx, duration);

    return ncclSuccess;
}

} // namespace details

inline ncclResult_t event_stop(void *eHandle) {
    logger::debug("Event stop for proxy");

    auto *event = static_cast<EventBase *>(eHandle);

    switch (event->type) {
    case ncclProfileProxyOp:
        return details::event_stop_proxyOp(eHandle);
    case ncclProfileProxyStep:
        return details::event_stop_proxyStep(eHandle);
    case ncclProfileProxyCtrl:
        return details::event_stop_proxyCtrl(eHandle);
    default:
        logger::error("Event stop called with unknown proxy type");
        return ncclInvalidArgument; // Unsupported proxy type
    }
}
} // namespace ncclsee::v4::proxy

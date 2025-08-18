#pragma once

#include <ranges>

#include <nccl/profiler.h>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/utils/EventPool.hpp"

#include "ncclsee/v4/output/output.hpp"

namespace ncclsee::v4 {

static constexpr size_t DEFAULT_POOL_SIZE = 65536;

static auto NCCLSEE_POOL_SIZE_ENV = "NCCLSEE_POOL_SIZE";

static const size_t NCCLSEE_POOL_SIZE = []() {
    size_t pool_size = DEFAULT_POOL_SIZE;

    const char *env_size = std::getenv(NCCLSEE_POOL_SIZE_ENV);

    if (env_size != nullptr) {
        try {
            pool_size = std::stoul(env_size);
        } catch ([[maybe_unused]] const std::exception &e) {
            logger::warn("Invalid value for {}: {}. Using default size {}.",
                         NCCLSEE_POOL_SIZE_ENV, env_size, DEFAULT_POOL_SIZE);
        }
    }

    logger::debug("Event pool size: {}", pool_size);

    return pool_size;
}();

struct Context {
  private:
    static auto callback_group([[maybe_unused]] const size_t idx,
                               const Group &event) -> FlushDecision {
        if (not event.is_complete()) {
            return FlushDecision::Keep;
        }
        output::write_event(&event);
        return FlushDecision::Remove;
    }

    static auto callback_proxyCtrl([[maybe_unused]] const size_t idx,
                                   const ProxyCtrl &event) -> FlushDecision {
        if (not event.is_complete()) {
            return FlushDecision::Keep;
        }
        output::write_event(&event);
        return FlushDecision::Remove;
    }

  public:
    EventPool<Group> groups;         // Pool for group events
    EventPool<ProxyCtrl> proxy_ctrl; // Pool for proxy control events

    std::atomic<id_t> next_op_id{0}; // Next operation ID to assign

    std::atomic<id_t> next_collective_id{0};
    std::atomic<id_t> next_group_id{0};
    std::atomic<id_t> next_kernelCh_id{0};
    std::atomic<id_t> next_net_id{0};
    std::atomic<id_t> next_p2p_id{0};
    std::atomic<id_t> next_proxyOp_id{0};
    std::atomic<id_t> next_proxyStep_id{0};
    std::atomic<id_t> next_proxyCtrl_id{0};

    auto next_operation_id() {
        return next_op_id.fetch_add(1, std::memory_order_relaxed);
    }

    auto next_event_id(auto type) {
        switch (type) {
        case ncclProfileGroup:
            return next_group_id.fetch_add(1, std::memory_order_relaxed);
        case ncclProfileColl:
            return next_collective_id.fetch_add(1, std::memory_order_relaxed);
        case ncclProfileKernelCh:
            return next_kernelCh_id.fetch_add(1, std::memory_order_relaxed);
        case ncclProfileNetPlugin:
            return next_net_id.fetch_add(1, std::memory_order_relaxed);
        case ncclProfileP2p:
            return next_p2p_id.fetch_add(1, std::memory_order_relaxed);
        case ncclProfileProxyOp:
            return next_proxyOp_id.fetch_add(1, std::memory_order_relaxed);
        case ncclProfileProxyStep:
            return next_proxyStep_id.fetch_add(1, std::memory_order_relaxed);
        case ncclProfileProxyCtrl:
            return next_proxyCtrl_id.fetch_add(1, std::memory_order_relaxed);
        default:
            logger::error("Unknown event type: {}", type);
            return static_cast<id_t>(0);
        }
    }

    Context()
        : groups(NCCLSEE_POOL_SIZE, &callback_group),
          proxy_ctrl(NCCLSEE_POOL_SIZE, &callback_proxyCtrl) {}

    template <typename EventType>
    static auto create_event(void *context_ptr, void **eHandle,
                             ncclProfilerEventDescr_v4_t *eDescr)
        -> EventType & {
        auto context = static_cast<Context *>(context_ptr);

        const auto parent = static_cast<EventBase *>(eDescr->parentObj);

        const auto &[it, success] = parent->children.emplace(
            std::make_unique<EventType>(*eDescr, context));

        if (!success) {
            logger::error("Event start failed to emplace event of type {}",
                          eDescr->type);
        }

        auto *event = it->get();
        *eHandle = event;

        logger::trace("Event added to pool (rank: {}, op. id: {}, type: {})",
                      event->rank, event->operation_id, event->type);

        return *dynamic_cast<EventType *>(event);
    }

    static auto create_group(void *context_ptr, void **eHandle,
                             ncclProfilerEventDescr_v4_t *eDescr) -> Group & {
        auto context = static_cast<Context *>(context_ptr);
        const auto [idx, it, success] =
            context->groups.emplace(*eDescr, context);

        if (!success) {
            logger::error("Group start failed to emplace event of type {}",
                          eDescr->type);
        }

        auto &event = it->second;
        *eHandle = &event;

        logger::trace("Event added to pool (rank: {}, op. id: {}, type: {})",
                      event.rank, event.operation_id, event.type);

        return event;
    }

    static auto create_proxyCtrl(void *context_ptr, void **eHandle,
                                 ncclProfilerEventDescr_v4_t *eDescr)
        -> ProxyCtrl & {
        auto context = static_cast<Context *>(context_ptr);
        const auto [idx, it, success] =
            context->proxy_ctrl.emplace(*eDescr, context);

        if (!success) {
            logger::error("Group start failed to emplace event of type {}",
                          eDescr->type);
        }

        auto &event = it->second;
        *eHandle = &event;

        logger::trace("Event added to pool (rank: {}, op. id: {}, type: {})",
                      event.rank, event.operation_id, event.type);

        return event;
    }
};

} // namespace ncclsee::v4
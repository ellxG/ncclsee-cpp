#pragma once

#include <nccl/profiler.h>

#include <atomic>
#include <exception>
#include <memory>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/v4/output/printer.hpp"

#include "ncclsee/utils/EventPool.hpp"
#include "ncclsee/utils/logger.hpp"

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
        auto *ctx = static_cast<Context *>(event.ctx);
        ctx->printer.write_event(static_cast<const EventBase *>(&event));
        return FlushDecision::Remove;
    }

    static auto callback_proxyCtrl([[maybe_unused]] const size_t idx,
                                   const ProxyCtrl &event) -> FlushDecision {
        if (not event.is_complete()) {
            return FlushDecision::Keep;
        }
        auto *ctx = static_cast<Context *>(event.ctx);
        ctx->printer.write_event(static_cast<const EventBase *>(&event));
        return FlushDecision::Remove;
    }

    static auto event_factory(ncclProfilerEventDescr_v4_t *eDescr, Context *ctx)
        -> EventBase * {
        logger::trace("Creating event of type {} ({})", eDescr->type,
                      type_to_str(eDescr->type));
        switch (eDescr->type) {
        case ncclProfileGroup:
            return new Group(*eDescr, ctx);
        case ncclProfileColl:
            return new Collective(*eDescr, ctx);
        case ncclProfileP2p:
            return new P2P(*eDescr, ctx);
        case ncclProfileProxyOp:
            return new ProxyOp(*eDescr, ctx);
        case ncclProfileProxyStep:
            return new ProxyStep(*eDescr, ctx);
        case ncclProfileProxyCtrl:
            return new ProxyCtrl(*eDescr, ctx);
        case ncclProfileKernelCh:
            return new KernelCh(*eDescr, ctx);
        case ncclProfileNetPlugin:
            return new Net(*eDescr, ctx);
        default:
            logger::error("Unknown event type: {}", eDescr->type);
            return nullptr;
        }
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

    template <typename EventType>
    static auto create_event_generic(void *context_ptr, void **eHandle,
                                     ncclProfilerEventDescr_v4_t *eDescr)
        -> EventType & {
        const auto context = static_cast<Context *>(context_ptr);

        const auto parent = static_cast<EventBase *>(eDescr->parentObj);

        auto *event = event_factory(eDescr, context);
        if (!event) {
            throw std::runtime_error("Failed to create event of type " +
                                     std::to_string(eDescr->type));
        }

        const auto &[it, success] =
            parent->children.emplace(std::unique_ptr<EventBase>(event));

        if (!success) {
            logger::error("Event start failed to emplace event of type {}",
                          eDescr->type);
        }
        *eHandle = event;

        logger::trace("Event added to pool (rank: {}, op. id: {}, type: {})",
                      event->rank, event->operation_id, event->type);

        return *static_cast<EventType *>(event);
    }

  public:
    const char *comm_name;
    uint64_t comm_hash;
    int n_nodes;
    int n_ranks;

    output::Printer printer;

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

    Context(const char *comm_name, uint64_t comm_hash, int n_nodes, int n_ranks)
        : comm_name(comm_name), //
          comm_hash(comm_hash), //
          n_nodes(n_nodes),     //
          n_ranks(n_ranks),     //
          printer(output::json_file_path(comm_hash),
                  output::csv_file_path(comm_hash)),  //
          groups(NCCLSEE_POOL_SIZE, &callback_group), //
          proxy_ctrl(NCCLSEE_POOL_SIZE, &callback_proxyCtrl) {}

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

    template <typename EventType>
    static auto create_event(void *context_ptr, void **eHandle,
                             ncclProfilerEventDescr_v4_t *eDescr)
        -> EventType & {
        if constexpr (std::is_same<EventType, Group>::value) {
            return create_group(context_ptr, eHandle, eDescr);
        } else if constexpr (std::is_same<EventType, ProxyCtrl>::value) {
            return create_proxyCtrl(context_ptr, eHandle, eDescr);
        } else {
            return create_event_generic<EventType>(context_ptr, eHandle,
                                                   eDescr);
        }
    }
};

} // namespace ncclsee::v4
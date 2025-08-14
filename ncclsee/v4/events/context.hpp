#pragma once

#include <ranges>

#include <nccl/profiler.h>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/utils/EventPool.hpp"

#include "ncclsee/v4/output/profiler/profiler.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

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
    EventPool<Group> groups;         // Pool for group events
    EventPool<Collective> coll;      // Pool for collective events
    EventPool<P2P> p2p;              // Pool for P2P events
    EventPool<ProxyOp> proxy_op;     // Pool for proxy operation
    EventPool<ProxyStep> proxy_step; // Pool for proxy step events
    EventPool<ProxyCtrl> proxy_ctrl; // Pool for proxy control events
    EventPool<Net> net_plugin;       // Pool for network plugin events
    EventPool<KernelCh> kernel_ch;   // Pool for kernel channel events

    std::atomic<id_t> next_op_id{0}; // Next operation ID to assign

    auto next_operation_id() {
        return next_op_id.fetch_add(1, std::memory_order_relaxed);
    }

    Context()
        : groups(NCCLSEE_POOL_SIZE),     //
          coll(NCCLSEE_POOL_SIZE),       //
          p2p(NCCLSEE_POOL_SIZE),        //
          proxy_op(NCCLSEE_POOL_SIZE),   //
          proxy_step(NCCLSEE_POOL_SIZE), //
          proxy_ctrl(NCCLSEE_POOL_SIZE), //
          net_plugin(NCCLSEE_POOL_SIZE), //
          kernel_ch(NCCLSEE_POOL_SIZE) {}

    ~Context() {
        for (const auto &group : groups | std::views::values) {
            tracer::write_event(&group);
        }
        profiler::ProfilerTable table;
        for (const auto &group : groups | std::views::values) {
            const auto *event_ptr = static_cast<const EventBase *>(&group);
            table.add_entry(event_ptr);
        }
    }

    static auto &add_event_to_pool(auto &container, void *context_ptr,
                                   void **eHandle,
                                   ncclProfilerEventDescr_v4_t *eDescr) {
        auto context = static_cast<Context *>(context_ptr);

        const auto &[idx, it, success] = container.emplace(*eDescr, context);
        if (!success) {
            logger::error("Event start failed to emplace event of type {}",
                          eDescr->type);
        }
        auto &event = it->second;
        event.pool_idx = idx;

        *eHandle = &event;

        logger::trace("Event added to pool (rank: {}, op. id: {}, type: {})",
                      event.rank, event.operation_id, event.type);

        return it->second;
    }
};

} // namespace ncclsee::v4
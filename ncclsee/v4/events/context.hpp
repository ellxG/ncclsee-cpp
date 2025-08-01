#pragma once

#include <atomic>
#include <deque>

#include <nccl/profiler.h>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/utils/EventPool.hpp"

namespace ncclsee::v4 {

static constexpr size_t DEFAULT_POOL_SIZE = 65536;

static const char *NCCLSEE_POOL_SIZE_ENV = "NCCLSEE_POOL_SIZE";

static const size_t NCCLSEE_POOL_SIZE = []() {
    size_t pool_size = DEFAULT_POOL_SIZE;

    const char *env_size = std::getenv(NCCLSEE_POOL_SIZE_ENV);

    if (env_size) {
        try {
            pool_size = std::stoul(env_size);
        } catch (const std::exception &e) {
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

    Context()
        : groups(NCCLSEE_POOL_SIZE), coll(NCCLSEE_POOL_SIZE),
          p2p(NCCLSEE_POOL_SIZE), proxy_op(NCCLSEE_POOL_SIZE),
          proxy_step(NCCLSEE_POOL_SIZE), proxy_ctrl(NCCLSEE_POOL_SIZE),
          net_plugin(NCCLSEE_POOL_SIZE), kernel_ch(NCCLSEE_POOL_SIZE) {}

    static auto &add_event_to_pool(auto &container, void *context,
                                   void **eHandle,
                                   ncclProfilerEventDescr_v4_t *eDescr) {
        const auto &[idx, it, success] = container.emplace(*eDescr);
        if (!success) {
            logger::error("Event start failed to emplace event of type {}",
                          eDescr->type);
        }
        auto &event = it->second;

        event.idx = idx;
        event.ctx = static_cast<Context *>(context);
        event.parentObj = eDescr->parentObj;

        if (event.parentObj) {
            auto *parent = static_cast<EventBase *>(event.parentObj);
            parent->children.insert(&event);
        }

        event.start = time_point_t::clock::now();

        *eHandle = &event;

        return it->second;
    }
};

} // namespace ncclsee::v4
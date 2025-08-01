#pragma once

#include <atomic>
#include <deque>

#include <nccl/profiler.h>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/utils/EventPool.hpp"

namespace ncclsee::v4 {

static constexpr size_t POOL_SIZE = 65536;

struct Context {
    // template <typename T> using EventPool = std::deque<T>;

    EventPool<Group> groups;         // Pool for group events
    EventPool<Collective> coll;      // Pool for collective events
    EventPool<P2P> p2p;              // Pool for P2P events
    EventPool<ProxyOp> proxy_op;     // Pool for proxy operation
    EventPool<ProxyStep> proxy_step; // Pool for proxy step events
    EventPool<ProxyCtrl> proxy_ctrl; // Pool for proxy control events
    EventPool<Net> net_plugin;       // Pool for network plugin events
    EventPool<KernelCh> kernel_ch;   // Pool for kernel channel events

    Context()
        : groups(POOL_SIZE), coll(POOL_SIZE), p2p(POOL_SIZE),
          proxy_op(POOL_SIZE), proxy_step(POOL_SIZE), proxy_ctrl(POOL_SIZE),
          net_plugin(POOL_SIZE), kernel_ch(POOL_SIZE) {}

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
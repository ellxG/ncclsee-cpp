#pragma once

#include <atomic>
#include <deque>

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
};

} // namespace ncclsee::v4
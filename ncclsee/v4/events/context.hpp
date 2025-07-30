#pragma once

#include <array>
#include <atomic>

#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4 {

static constexpr size_t POOL_SIZE = 1024; // Size of the event pool

struct Context {
    template <typename T> using EventPool = std::vector<T>;

    EventPool<struct Group> groups;         // Pool for group events
    EventPool<struct Collective> coll;      // Pool for collective events
    EventPool<struct P2P> p2p;              // Pool for P2P events
    EventPool<struct ProxyOp> proxy_op;     // Pool for proxy operation
    EventPool<struct ProxyStep> proxy_step; // Pool for proxy step events
    EventPool<struct ProxyCtrl> proxy_ctrl; // Pool for proxy control events
    EventPool<struct Net> net_plugin;       // Pool for network plugin events
    EventPool<struct KernelCh> kernel_ch;   // Pool for kernel channel events
};

} // namespace ncclsee::v4
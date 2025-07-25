#pragma once

#include <array>
#include <atomic>

#include "events/v2/event.hpp"

namespace ncclsee {

static constexpr size_t POOL_SIZE = 1024; // Size of the event pool

struct Context {
    // For each event type, we will have a pool of events
    template <typename T>
    using EventPool = std::array<T, POOL_SIZE>; // Define a pool type

    std::atomic<size_t> groups_idx = 0; // Index for group events
    EventPool<struct Group> groups;     // Pool for group events

    std::atomic<size_t> coll_idx = 0;  // Index for collective events
    EventPool<struct Collective> coll; // Pool for collective events

    std::atomic<size_t> p2p_idx = 0; // Index for P2P events
    EventPool<struct P2P> p2p;       // Pool for P2P events

    std::atomic<size_t> proxy_op_idx = 0; // Index for proxy operation events
    EventPool<struct ProxyOp> proxy_op;   // Pool for proxy operation events

    std::atomic<size_t> proxy_step_idx = 0; // Index for proxy step events
    EventPool<struct ProxyStep> proxy_step; // Pool for proxy step events

    std::atomic<size_t> proxy_ctrl_idx = 0; // Index for proxy control events
    EventPool<struct ProxyCtrl> proxy_ctrl; // Pool for proxy control events

    std::atomic<size_t> net_plugin_idx = 0; // Index for network plugin events
    EventPool<struct Net> net_plugin;       // Pool for network

    std::atomic<size_t> kernel_ch_idx = 0; // Index for kernel channel events
    EventPool<struct KernelCh> kernel_ch;  // Pool for kernel channel events
};

} // namespace ncclsee
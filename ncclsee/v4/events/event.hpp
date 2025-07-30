#pragma once

#include <nccl/profiler_v4.h>

#include "ncclsee/v4/utils/types.hpp"

namespace ncclsee::v4 {

struct Context;

struct EventBase : public ncclProfilerEventDescr_v4_t {
    size_t idx; // Index of the event in the pool

    Context *ctx; // Pointer to the context

    time_point_t start; // start time of the event
    time_point_t stop;  // stop time of the event
};

struct Group : public EventBase {};
struct Collective : public EventBase {};
struct P2P : public EventBase {};
struct ProxyOp : public EventBase {};
struct ProxyStep : public EventBase {};
struct ProxyCtrl : public EventBase {};
struct Net : public EventBase {};
struct KernelCh : public EventBase {};

} // namespace ncclsee::v4
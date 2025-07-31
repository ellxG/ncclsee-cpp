#pragma once

#include <numeric>
#include <set>

#include <nccl/profiler_v4.h>

#include "ncclsee/v4/utils/types.hpp"

// Event hierarchy in v4:
// Group event
//    |
//    +- Collective event
//    |  +- ProxyOp event
//    |  |  +- ProxyStep event
//    |  |     +- NetPlugin event
//    |  +- KernelCh event
//    |
//    +- Point-to-point event
//       +- ProxyOp event
//       |  +- ProxyStep event
//       |     +- NetPlugin event
//       +- KernelCh event
//
// ProxyCtrl event

namespace ncclsee::v4 {

struct Context;

inline std::string_view type_to_str(int type) {
    switch (type) {
    case ncclProfileColl:
        return "Collective";
    case ncclProfileP2p:
        return "Point-to-Point";
    case ncclProfileProxyOp:
        return "ProxyOp";
    case ncclProfileProxyStep:
        return "ProxyStep";
    case ncclProfileProxyCtrl:
        return "ProxyCtrl";
    case ncclProfileKernelCh:
        return "KernelCh";
    case ncclProfileNetPlugin:
        return "NetPlugin";
    case ncclProfileGroup:
        return "Group";
    default:
        logger::error("Unknown event type: {}", type);
        return "Unknown";
    }
}

struct EventBase : public ncclProfilerEventDescr_v4_t {
    size_t idx; // Index of the event in the pool

    Context *ctx; // Pointer to the context

    time_point_t start; // start time of the event
    time_point_t stop;  // stop time of the event

    std::set<EventBase *> children; // Child events

    EventBase(ncclProfilerEventDescr_v4_t &descr) {
        static_cast<ncclProfilerEventDescr_v4_t &>(*this) = descr;
        start = time_point_t::clock::now();
    }

    virtual double duration() const {
        if (stop == time_point_t()) {
            return 0.0; // Event has not stopped yet
        }
        return std::chrono::duration<double>(stop - start).count();
    }

    inline void report(int level = 0) const {
        const auto children_accumulated_time =
            std::accumulate(children.begin(), children.end(), 0.0,
                            [](double sum, const EventBase *child) {
                                return sum + child->duration();
                            });

        std::string tabs = std::string(level * 2, ' ');
        logger::trace("{}{} (rank: {}, idx: {}, children: {}). Duration: {} s. "
                      "Children accumulated time: {} s",
                      tabs, type_to_str(type), rank, idx, children.size(),
                      duration(), children_accumulated_time);
    };

    void report_parent() {
        if (parentObj) {
            return reinterpret_cast<EventBase *>(parentObj)->report_parent();
        }
        report_children();
    }

    void report_children(int level = 0) const {
        this->report(level);
        for (const auto *child : children) {
            child->report_children(level + 1);
        }
    }
};

struct Collective : public EventBase {
    using EventBase::EventBase;
};
struct P2P : public EventBase {
    using EventBase::EventBase;
};
struct ProxyOp : public EventBase {
    using EventBase::EventBase;
};
struct ProxyStep : public EventBase {
    using EventBase::EventBase;
};
struct ProxyCtrl : public EventBase {
    using EventBase::EventBase;
};
struct Net : public EventBase {
    using EventBase::EventBase;
};

struct KernelCh : public EventBase {
    using EventBase::EventBase;

    uint64_t ptimer_start;
    uint64_t ptimer_stop;

    double duration() const override {
        if (ptimer_stop == 0) {
            return 0.0; // Event has not stopped yet
        }
        return utils::ptimers_to_secs(ptimer_start, ptimer_stop);
    }
};

struct Group : public EventBase {
    using EventBase::EventBase;
};

} // namespace ncclsee::v4
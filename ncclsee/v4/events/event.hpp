#pragma once

#include <numeric>
#include <set>
#include <string_view>

#include <nccl/profiler.h>
#include <nccl/profiler_v4.h>

#include "ncclsee/utils/clock.hpp"
#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/types.hpp"
#include "ncclsee/utils/utils.hpp"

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

struct EventBase : ncclProfilerEventDescr_v4_t {
    id_t operation_id; // Operation ID

    id_t event_id; // Event ID

    Context *ctx; // Pointer to the context

    time_point_t start; // start time of the event
    time_point_t stop;  // stop time of the event

    std::set<std::unique_ptr<EventBase>> children; // Child events

    EventBase() = delete;

    explicit EventBase(ncclProfilerEventDescr_v4_t &descr, Context *ctx);

    virtual ~EventBase() = default;

    [[nodiscard]] virtual auto effective_start() const -> time_point_t {
        return start;
    }

    [[nodiscard]] virtual auto effective_stop() const -> time_point_t {
        auto impl_stop = this->stop;
        for (const auto &child : children) {
            impl_stop = std::max(impl_stop, child->effective_stop());
        }
        return impl_stop;
    }

    [[nodiscard]] double duration() const {
        if (stop == time_point_t()) {
            return 0.0; // Event has not stopped yet
        }
        return std::chrono::duration<double>(stop - start).count();
    }

    [[nodiscard]] virtual double runtime() const {
        const auto rt_start = effective_start();
        const auto rt_stop = effective_stop();

        return std::chrono::duration<double>(rt_stop - rt_start).count();
    }

    [[nodiscard]] virtual auto is_complete() const -> bool {
        auto complete = effective_stop() != time_point_t();
        for (const auto &child : children) {
            complete = complete && child->is_complete();
        }
        return complete;
    }

    void report(const int level = 0) const {
        const auto children_accumulated_time =
            std::accumulate(children.begin(), children.end(), 0.0,
                            [](const auto sum, const auto &child) {
                                return sum + child->duration();
                            });

        auto tabs = std::string(level * 2, ' ');
        logger::trace(
            "{}{} (rank: {}, op. id: {}, children: {}). Duration: {} s. "
            "Children accumulated time: {} s",
            tabs, type_to_str(type), rank, operation_id, children.size(),
            duration(), children_accumulated_time);
    };

    void report_parent() const {
        if (parentObj) {
            return static_cast<EventBase *>(parentObj)->report_parent();
        }
        report_children();
    }

    void report_children(const int level = 0) const {
        this->report(level);
        for (const auto &child : children) {
            child->report_children(level + 1);
        }
    }
};

struct Collective final : EventBase {
    Collective() = delete;
    Collective(ncclProfilerEventDescr_v4_t &descr, Context *ctx)
        : EventBase(descr, ctx) {}

    [[nodiscard]] auto is_complete() const -> bool override {
        // A collective operation should have at least nChannel kernels finished
        // The rest of the children should also be complete
        std::size_t n_kernels_finished = 0;
        for (const auto &child : children) {
            if (not child->is_complete()) {
                return false;
            }
            if (child->type == ncclProfileKernelCh) {
                n_kernels_finished++;
            }
        }
        return n_kernels_finished >= coll.nChannels;
    }
};

struct P2P final : EventBase {
    P2P() = delete;
    P2P(ncclProfilerEventDescr_v4_t &descr, Context *ctx)
        : EventBase(descr, ctx) {}
};

struct ProxyOp final : EventBase {
    ProxyOp() = delete;
    ProxyOp(ncclProfilerEventDescr_v4_t &descr, Context *ctx)
        : EventBase(descr, ctx) {}
};

struct ProxyStep final : EventBase {
    ProxyStep() = delete;
    ProxyStep(ncclProfilerEventDescr_v4_t &descr, Context *ctx)
        : EventBase(descr, ctx) {}
};

struct ProxyCtrl final : EventBase {
    ProxyCtrl() = delete;
    ProxyCtrl(ncclProfilerEventDescr_v4_t &descr, Context *ctx)
        : EventBase(descr, ctx) {}
};

struct Net final : EventBase {
    Net() = delete;
    Net(ncclProfilerEventDescr_v4_t &descr, Context *ctx)
        : EventBase(descr, ctx) {}
};

struct KernelCh final : EventBase {
    KernelCh() = delete;

    // 1 ptimer cycle = 1 ns
    uint64_t ptimer_start_raw;
    uint64_t ptimer_stop_raw;

    uint64_t ptimer_start;
    uint64_t ptimer_stop;

    KernelCh(ncclProfilerEventDescr_v4_t &descr, Context *ctx)
        : EventBase(descr, ctx), ptimer_start_raw(descr.kernelCh.pTimer),
          ptimer_stop_raw(0),
          ptimer_start(descr.kernelCh.pTimer + utils::gpu_clock_offset()),
          ptimer_stop(0) {}

    [[nodiscard]] auto effective_start() const -> time_point_t override {
        // Because of the GPU clock offset, we need to make sure that the kernel
        // doesn't start before the parent event
        const auto kernel_start =
            time_point_t(std::chrono::nanoseconds(ptimer_start));
        return std::max(kernel_start,
                        static_cast<EventBase *>(parentObj)->effective_start());
    }

    [[nodiscard]] auto effective_stop() const -> time_point_t override {
        return effective_start() +
               std::chrono::nanoseconds(ptimer_stop - ptimer_start);
    }

    [[nodiscard]] double runtime() const override {
        if (std::cmp_equal(ptimer_stop, 0)) {
            return 0.0; // Event has not stopped yet
        }
        return utils::ptimers_to_secs(ptimer_start, ptimer_stop);
    }
};

struct Group final : EventBase {
    Group() = delete;
    Group(ncclProfilerEventDescr_v4_t &descr, Context *ctx)
        : EventBase(descr, ctx) {}
};

} // namespace ncclsee::v4
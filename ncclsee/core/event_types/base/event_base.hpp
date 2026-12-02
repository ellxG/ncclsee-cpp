#pragma once

#include "nccl/profiler.h"

#include "../../stopwatch.hpp"
#include "ncclsee/core/version.hpp"

#include <numeric>
#include <set>

namespace ncclsee::core {

inline std::string_view type_to_str(int type) {
  switch (type) {
    case ncclProfileGroup:
      return "Group";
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
    case ncclProfileGroupApi:
      return "Group API";
    case ncclProfileCollApi:
      return "Collective API";
    case ncclProfileP2pApi:
      return "Point-to-Point API";
    case ncclProfileKernelLaunch:
      return "Kernel Launch";
    case ncclProfileCeColl:
      return "Copy Engine Collective";
    case ncclProfileCeSync:
      return "Copy Engine Sync";
    case ncclProfileCeBatch:
      return "Copy Engine Batch";
    case ncclProfileKernelPhase:
      return "Kernel Phase";
    default:
      NCCLSEE_LOG_ERROR("String view: Unknown event type: {}", type);
      return "Unknown";
  }
}

struct EventBase : EventDescr_t {
  id_t global_id; // Operation ID
  id_t event_id; // Event ID

  Stopwatch watch;

  std::set<std::unique_ptr<EventBase>> children; // Child event_types

  EventBase() = delete;

  explicit EventBase(const EventDescr_t& descr, id_t event_id, [[maybe_unused]] std::atomic<id_t>& global_id_ref, Stopwatch watch);

  virtual ~EventBase() = default;

  [[nodiscard]] virtual auto effective_start() const -> time_point_t { return watch.start_time; }

  [[nodiscard]] virtual auto effective_stop() const -> time_point_t {
    auto impl_stop = watch.stop_time;
    for (const auto& child : children) {
      impl_stop = std::max(impl_stop, child->effective_stop());
    }
    return impl_stop;
  }

  [[nodiscard]] double duration() const {
    return watch.duration();
  }

  [[nodiscard]] virtual double runtime() const {
    const auto rt_start = effective_start();
    const auto rt_stop = effective_stop();

    return std::chrono::duration<double>(rt_stop - rt_start).count();
  }

  [[nodiscard]] virtual auto is_complete() const -> bool {
    auto complete = effective_stop() != time_point_t();
    for (const auto& child : children) {
      complete = complete && child->is_complete();
    }
    return complete;
  }

  void report(const int level = 0) const {
    const auto children_accumulated_time =
        std::accumulate(children.begin(), children.end(), 0.0,
                        [](const auto sum, const auto& child) { return sum + child->duration(); });

    auto tabs = std::string(level * 2, ' ');
    NCCLSEE_LOG_TRACE("{}{} (rank: {}, op. id: {}, children: {}). Duration: {} s. "
                  "Children accumulated time: {} s",
                  tabs, type_to_str(type), rank, global_id, children.size(), duration(),
                  children_accumulated_time);
  }

  void report_parent() const {
    if (parentObj) {
      return static_cast<EventBase*>(parentObj)->report_parent();
    }
    report_children();
  }

  void report_children(const int level = 0) const {
    this->report(level);
    for (const auto& child : children) {
      child->report_children(level + 1);
    }
  }
};
} // namespace ncclsee::core
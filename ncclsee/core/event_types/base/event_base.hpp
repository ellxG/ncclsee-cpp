#pragma once

#include "nccl/profiler.h"

#include "ncclsee/core/version.hpp"
#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/types.hpp"

#include <atomic>
#include <memory>
#include <numeric>
#include <set>
#include <string_view>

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

  uint64_t start_time;
  uint64_t stop_time;
  bool stopped;

  std::set<std::unique_ptr<EventBase>> children; // Child event_types

  EventBase() = delete;

  explicit EventBase(const EventDescr_t& descr, id_t event_id,
    [[maybe_unused]] std::atomic<id_t>& global_id_ref, uint64_t start_time);

  virtual ~EventBase() = default;

  [[nodiscard]] virtual auto effective_start() const -> uint64_t { return start_time; }

  [[nodiscard]] virtual auto effective_stop() const -> uint64_t {
    auto impl_stop = stop_time;
    for (const auto& child : children) {
      impl_stop = std::max(impl_stop, child->effective_stop());
    }
    return impl_stop;
  }

  [[nodiscard]] virtual uint64_t duration_ns() const {
    return stop_time - start_time;
  }

  [[nodiscard]] uint64_t duration_us_trunc() const noexcept {
    return duration_ns() / 1000ULL;
  }

  [[nodiscard]] virtual uint64_t runtime() const {
    return effective_stop() - effective_start();
  }

  [[nodiscard]] virtual auto is_complete() const -> bool {
    auto complete = stopped;
    for (const auto& child : children) {
      complete = complete && child->is_complete();
    }
    return complete;
  }

  void report(const int level = 0) const {
    const auto children_accumulated_time =
        std::accumulate(children.begin(), children.end(), 0.0,
                        [](const auto sum, const auto& child) { return sum + child->duration_ns(); });

    auto tabs = std::string(level * 2, ' ');
    NCCLSEE_LOG_TRACE("{}{} (rank: {}, op. id: {}, children: {}). Duration: {} ns. "
                  "Children accumulated time: {} ns",
                  tabs, type_to_str(type), rank, global_id, children.size(), duration_ns(),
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
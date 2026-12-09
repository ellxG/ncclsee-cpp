#pragma once

#include <nlohmann/json.hpp>
#include <utility>

#include "ncclsee/utils/types.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/core/event_types/ce_coll/ce_coll.hpp"
#include "ncclsee/core/event_types/coll_api/coll_api.hpp"
#include "ncclsee/core/event_types/collective/collective.hpp"
#include "ncclsee/core/event_types/event_base.hpp"
#include "ncclsee/core/event_types/group/group.hpp"
#include "ncclsee/core/event_types/group_api/group_api.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch.hpp"
#include "ncclsee/core/event_types/kernel_launch/kernel_launch.hpp"
#include "ncclsee/core/event_types/kernel_phase/kernel_phase.hpp"
#include "ncclsee/core/event_types/p2p/p2p.hpp"
#include "ncclsee/core/event_types/p2p_api/p2p_api.hpp"
#include "ncclsee/core/event_types/proxy/proxy_ctrl.hpp"
#include "ncclsee/core/event_types/proxy/proxy_op.hpp"
#include "ncclsee/core/event_types/proxy/proxy_step.hpp"

namespace ncclsee::core::tracer {
enum class TracerVerbosity { MINIMAL, MODERATE, VERBOSE };

constexpr auto NCCLSEE_DEFAULT_TRACING_VERBOSITY = TracerVerbosity::MINIMAL;
constexpr auto NCCLSEE_TRACING_VERBOSITY_ENV = "NCCLSEE_TRACING_VERBOSITY";

static const auto GET_NCCLSEE_TRACING_VERBOSITY = []() {
  const auto* env_mode = std::getenv(NCCLSEE_TRACING_VERBOSITY_ENV);
  if (!env_mode) {
    return NCCLSEE_DEFAULT_TRACING_VERBOSITY;
  }

  if (std::strcmp(env_mode, "minimal") == 0) {
    return TracerVerbosity::MINIMAL;
  }

  if (std::strcmp(env_mode, "moderate") == 0) {
    return TracerVerbosity::MODERATE;
  }

  if (std::strcmp(env_mode, "verbose") == 0) {
    return TracerVerbosity::VERBOSE;
  }

  NCCLSEE_LOG_WARN("Unknown tracing verbosity: {}. Options are: [minimal, verbose]."
               " Using default mode: minimal",
               env_mode);

  return NCCLSEE_DEFAULT_TRACING_VERBOSITY;
}();

class Tracer {
  const TracerVerbosity verbosity_;
  std::filesystem::path file_;

  Metadata info_;

  const time_point_system_t system_time_sync;
  const time_point_t steady_time_sync;

  uint64_t clock_diff_system_steady;

  void write_header(FILE* f) const {
    NCCLSEE_LOG_INFO("Writing tracing data to {}", file_.string());
    fprintf(f, "{\n"                    // Start of the JSON object
               "\"traceEvents\": [\n"); // Start of the traceEvents array
  }

  void write_tailer(FILE* f) const {
    fprintf(f, "\t{}\n" // Empty event to close the trace
               "]\n"    // Close traceEvents array
               "}");    // Close the JSON object
    NCCLSEE_LOG_INFO("Tracing data written to {}", file_.string());
  }


public:
  [[nodiscard]] uint64_t align_to_system_clock(const uint64_t steady_time) const {
    return clock_diff_system_steady + steady_time;
  }

  void write_common(const char* name, const char* category, const EventBase* event, FILE* file,
                    const nlohmann::json& extra_args, pid_t tid_adjusted) const;

  void write(const EventBase* event, FILE* file) const;
  void write(const GroupApi* event, FILE* file) const;
  void write(const CollApi* event, FILE* file) const;
  void write(const P2PApi* event, FILE* file) const;
  void write(const Group* event, FILE* file) const;
  void write(const Collective* event, FILE* file) const;
  void write(const P2P* event, FILE* file) const;
  void write(const ProxyOp* event, FILE* file) const;
  void write(const ProxyStep* event, FILE* file) const;
  void write(const ProxyCtrl* event, FILE* file) const;
  void write(const KernelCh* event, FILE* file) const;
  void write(const KernelLaunch* event, FILE* file) const;
  void write(const KernelPhase* event, FILE* file) const;
  void write(const CeCollective* event, FILE* file) const;

  Tracer() = delete;

  explicit Tracer(std::filesystem::path file, Metadata info_)
      : verbosity_(GET_NCCLSEE_TRACING_VERBOSITY),
        file_(std::move(file)),
        info_(info_),
        system_time_sync(std::chrono::system_clock::now()),
        steady_time_sync(std::chrono::steady_clock::now())
  {
    const auto sys_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                          system_time_sync.time_since_epoch())
                          .count();
    const auto steady_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                               steady_time_sync.time_since_epoch())
                               .count();
    [[unlikely]] if (sys_ns < steady_ns) {
      NCCLSEE_LOG_WARN("CLOCKS ARE NOT ALIGNED. comm ID: {}", info_.commId);
      clock_diff_system_steady = 0;
    } else {
      clock_diff_system_steady = static_cast<uint64_t>(sys_ns - steady_ns);
    }
    write_header(File(file_).get());
  }

  ~Tracer() { write_tailer(File(file_).get()); }

  void write(const EventBase* event) const { write(event, File(file_).get()); }
};

} // namespace ncclsee::core::tracer
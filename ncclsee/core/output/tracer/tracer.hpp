#pragma once

#include <nlohmann/json.hpp>
#include <utility>

#include "ncclsee/utils/types.hpp"
#include "ncclsee/utils/utils.hpp"

#include "ncclsee/core/event_types/base/event_base.hpp"
#include "ncclsee/core/event_types/collective/collective.hpp"
#include "ncclsee/core/event_types/group/group.hpp"
#include "ncclsee/core/event_types/kernel_ch/kernel_ch.hpp"
#include "ncclsee/core/event_types/kernel_phase/kernel_phase.hpp"
#include "ncclsee/core/event_types/p2p/p2p.hpp"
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

  MetaInfo info_;

  const time_point_system_t system_time_sync;
  const time_point_t steady_time_sync;

  const uint64_t epoch_time;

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

  [[nodiscard]] uint64_t align_clock_times(const time_point_t time_point) const {
    const auto diff_ns =
        std::chrono::duration_cast<std::chrono::nanoseconds>(time_point - steady_time_sync).count();
    return static_cast<uint64_t>(static_cast<int64_t>(epoch_time) + diff_ns);
  }

  void write_common(const char* name, const char* category, const EventBase* event, FILE* file,
                    const nlohmann::json& extra_args, pid_t tid_adjusted) const;

  void write(const EventBase* event, FILE* file) const;
  void write(const Group* event, FILE* file) const;
  void write(const Collective* event, FILE* file) const;
  void write(const P2P* event, FILE* file) const;
  void write(const ProxyOp* event, FILE* file) const;
  void write(const ProxyStep* event, FILE* file) const;
  void write(const ProxyCtrl* event, FILE* file) const;
  void write(const KernelCh* event, FILE* file) const;
  void write(const KernelPhase* event, FILE* file) const;

public:
  Tracer() = delete;

  explicit Tracer(std::filesystem::path file, MetaInfo info_)
      : verbosity_(GET_NCCLSEE_TRACING_VERBOSITY),
        file_(std::move(file)),
        info_(info_),
        system_time_sync(std::chrono::system_clock::now()),
        steady_time_sync(std::chrono::steady_clock::now()),
        epoch_time(utils::ns_since_epoch(system_time_sync)) {
    write_header(File(file_).get());
  }

  ~Tracer() { write_tailer(File(file_).get()); }

  void write(const EventBase* event) const { write(event, File(file_).get()); }
};

} // namespace ncclsee::core::tracer
#pragma once

#include <filesystem>
#include <memory>

#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/profiler/profiler.hpp"
#include "ncclsee/core/event_types/base/event_base.hpp"
#include "ncclsee/core/version.hpp"
#include "ncclsee/core/output/printer_version.hpp"

namespace ncclsee::core::output {

enum class OutputMode {
  Profiler, //
  Tracer,   //
  Full
};

constexpr auto NCCLSEE_DEFAULT_OUTPUT_MODE = OutputMode::Profiler;

constexpr auto NCCLSEE_OUTPUT_MODE_ENV = "NCCLSEE_MODE";

static const auto NCCLSEE_OUTPUT_MODE = []() {
  const auto* env_mode = std::getenv(NCCLSEE_OUTPUT_MODE_ENV);
  if (!env_mode) {
    return NCCLSEE_DEFAULT_OUTPUT_MODE;
  }

  if (std::strcmp(env_mode, "profiler") == 0) {
    return OutputMode::Profiler;
  }
  if (std::strcmp(env_mode, "tracer") == 0) {
    return OutputMode::Tracer;
  }
  if (std::strcmp(env_mode, "full") == 0) {
    return OutputMode::Full;
  }

  NCCLSEE_LOG_WARN("Unknown output mode: {}. Options are: [profiler, tracer, "
               "full]. Using default mode: profiler",
               env_mode);

  return NCCLSEE_DEFAULT_OUTPUT_MODE;
}();


class Printer {
  const OutputMode mode_ = NCCLSEE_DEFAULT_OUTPUT_MODE;

  Metadata info;

  std::unique_ptr<version::tracer::Tracer> tracer_;
  std::unique_ptr<version::profiler::Profiler> profiler_;

  std::filesystem::path tracer_output_file_;
  std::filesystem::path profiler_output_file_;

  void write_event_trace(const EventBase* event);
  void write_event_profiler(const EventBase* event);

public:
  Printer() = delete;

  Printer(Metadata info, std::filesystem::path tracer_output_file, std::filesystem::path profiler_output_file)
      : mode_(NCCLSEE_OUTPUT_MODE),
        info(info),
        tracer_output_file_(std::move(tracer_output_file)),
        profiler_output_file_(std::move(profiler_output_file)){}

  void write_event(const EventBase* event) {
    if (mode_ == OutputMode::Profiler or mode_ == OutputMode::Full) {
      write_event_profiler(event);
    }

    if (mode_ == OutputMode::Tracer or mode_ == OutputMode::Full) {
      write_event_trace(event);
    }
  }
};

} // namespace ncclsee::core::output
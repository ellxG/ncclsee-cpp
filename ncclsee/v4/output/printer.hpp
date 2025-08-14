#pragma once

#include "ncclsee/v4/output/profiler/profiler.hpp"
#include "ncclsee/v4/output/tracer/tracer.hpp"

namespace ncclsee::v4::output {

enum class OutputMode {
    Profiler, //
    Tracer,   //
    Full
};

constexpr auto NCCLSEE_DEFAULT_OUTPUT_MODE = OutputMode::Profiler;

constexpr auto NCCLSEE_OUTPUT_MODE_ENV = "NCCLSEE_MODE";

static const auto NCCLSEE_OUTPUT_MODE = []() {
    const auto *env_mode = std::getenv(NCCLSEE_OUTPUT_MODE_ENV);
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

    logger::warn("Unknown output mode: {}. Options are: [profiler, tracer, "
                 "full]. Using default mode: profiler",
                 env_mode);

    return NCCLSEE_DEFAULT_OUTPUT_MODE;
}();

class Printer {
    const OutputMode mode_ = NCCLSEE_DEFAULT_OUTPUT_MODE;

    std::unique_ptr<tracer::Tracer> tracer_;
    std::unique_ptr<profiler::Profiler> profiler_;

    std::filesystem::path tracer_output_file_;
    std::filesystem::path profiler_output_file_;

    void write_event_trace(const EventBase *event) {
        if (!tracer_) {
            tracer_ = std::make_unique<tracer::Tracer>(tracer_output_file_);
        }
        tracer_->write(event);
    }

    void write_event_profiler(const EventBase *event) {
        if (!profiler_) {
            profiler_ =
                std::make_unique<profiler::Profiler>(profiler_output_file_);
        }
        profiler_->add_entry(event);
    }

  public:
    Printer() = delete;

    Printer(std::filesystem::path tracer_output_file,
            std::filesystem::path profiler_output_file,
            const OutputMode mode = NCCLSEE_OUTPUT_MODE)
        : mode_(mode), tracer_output_file_(std::move(tracer_output_file)),
          profiler_output_file_(std::move(profiler_output_file)) {}

    void write_event(const EventBase *event) {
        if (NCCLSEE_OUTPUT_MODE == OutputMode::Profiler or
            NCCLSEE_OUTPUT_MODE == OutputMode::Full) {
            write_event_profiler(event);
        }

        if (NCCLSEE_OUTPUT_MODE == OutputMode::Tracer or
            NCCLSEE_OUTPUT_MODE == OutputMode::Full) {
            write_event_trace(event);
        }
    }
};

} // namespace ncclsee::v4::output
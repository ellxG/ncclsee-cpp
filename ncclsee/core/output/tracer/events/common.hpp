#pragma once

#include <nlohmann/json.hpp>

#include "ncclsee/core/context.hpp"
#include "ncclsee/core/event_types/base/event_base.hpp"

#include "ncclsee/utils/utils.hpp"

namespace ncclsee::core::tracer {
  inline void Tracer::write_common(const char *name, const char *category,
                                   const EventBase *event, FILE *file,
                                   const nlohmann::json &extra_args,
                                   pid_t tid_adjusted) const {

    nlohmann::json args;

    if (verbosity_ == TracerVerbosity::VERBOSE) {
      const nlohmann::json verbose_args = {
        {"commName", info_.comm_name ? info_.comm_name : "unnamed"},
        {"commID", utils::comm_hash_to_str(info_.commId)},
        {"nRanks", info_.n_ranks},
        {"nNodes", info_.n_nodes},
        {"devId", utils::device_id()}};
      args.merge_patch(verbose_args);
    }

    if (verbosity_ == TracerVerbosity::VERBOSE || verbosity_ == TracerVerbosity::MODERATE) {
      const nlohmann::json standard_args = {
        {"opId", event->global_id},
        {"rank", event->rank},
        {"start_us_raw", align_clock_times(event->watch.start_time)},
        {"stop_us_raw", align_clock_times(event->watch.stop_time)},
        {"eventDur_us", event->duration() * 1e6},
        {"runtime_us", event->runtime() * 1e6}};
      args.merge_patch(standard_args);
    }

    // Merge extra arguments if provided
    if (not extra_args.empty()) {
        args.merge_patch(extra_args);
    }

    const nlohmann::json begin = {
        {"name", name},
        {"cat", category},
        {"ph", "b"},
        {"id", event->event_id},
        {"pid", utils::getpid()},
        {"tid", tid_adjusted},
        {"ts", align_clock_times(event->effective_start()) / 1000},
        {"args", args}};

    fprintf(file, "\t%s,\n", begin.dump().c_str());

    const nlohmann::json end = {
        {"name", name},
        {"cat", category},
        {"ph", "e"},
        {"id", event->event_id},
        {"pid", utils::getpid()},
        {"tid", tid_adjusted},
        {"ts", align_clock_times(event->effective_stop()) / 1000}};

    fprintf(file, "\t%s,\n", end.dump().c_str());
}

} // namespace ncclsee::core::tracer::common
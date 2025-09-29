#pragma once

#include <sys/syscall.h>
#include <unistd.h>

#ifndef SYS_gettid
#error "SYS_gettid unavailable on this system"
#endif

#define gettid() ((pid_t)syscall(SYS_gettid))

#include <nlohmann/json.hpp>

#include "ncclsee/v4/events/context.hpp"
#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/utils/utils.hpp"

namespace ncclsee::v4::tracer::common {

inline void write(const char *name, const char *category,
                  const EventBase *event, FILE *file,
                  const nlohmann::json &extra_args) {
    const auto &ctx = event->ctx;

    nlohmann::json args = {
        {"commName", ctx->comm_name ? ctx->comm_name : "unnamed"},
        {"commHash", utils::comm_hash_to_str(ctx->comm_hash)},
        {"nRanks", ctx->n_ranks},
        {"nNodes", ctx->n_nodes},
        {"devId", utils::device_id()},
        {"opId", event->operation_id},
        {"rank", event->rank},
        {"start_us_raw", utils::us_since_epoch(event->start)},
        {"stop_us_raw", utils::us_since_epoch(event->stop)},
        {"eventDur_us", event->duration() * 1e6},
        {"runtime_us", event->runtime() * 1e6}};

    // Merge extra arguments if provided
    if (not extra_args.empty()) {
        args.merge_patch(extra_args);
    }

    const nlohmann::json begin = {
        {"name", name},
        {"cat", category},
        {"ph", "b"},
        {"id", event->event_id},
        {"pid", getpid()},
        {"tid", gettid()},
        {"ts", utils::us_since_epoch(event->effective_start())},
        {"args", args}};

    fprintf(file, "\t%s,\n", begin.dump().c_str());

    const nlohmann::json end = {
        {"name", name},
        {"cat", category},
        {"ph", "e"},
        {"id", event->event_id},
        {"pid", getpid()},
        {"tid", gettid()},
        {"ts", utils::us_since_epoch(event->effective_stop())}};

    fprintf(file, "\t%s,\n", end.dump().c_str());
}

} // namespace ncclsee::v4::tracer::common
#pragma once

#include <nlohmann/json.hpp>

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/utils/utils.hpp"

namespace ncclsee::v4::tracer::common {

inline void write(const char *name, const char *category,
                  const EventBase *event, FILE *file,
                  const nlohmann::json &extra_args) {
    nlohmann::json args = {{"devId", utils::device_id()},
                           {"opId", event->operation_id},
                           {"rank", event->rank}};

    // Merge extra arguments if provided
    if (not extra_args.empty()) {
        args.merge_patch(extra_args);
    }

    nlohmann::json begin = {{"name", name},
                            {"cat", category},
                            {"ph", "b"},
                            {"id", event->pool_idx},
                            {"pid", getpid()},
                            {"tid", gettid()},
                            {"ts", utils::us_since_start(event->start)},
                            {"args", args}};

    fprintf(file, "\t%s,\n", begin.dump().c_str());

    nlohmann::json end = {{"name", name},
                          {"cat", category},
                          {"ph", "e"},
                          {"id", event->pool_idx},
                          {"pid", getpid()},
                          {"tid", gettid()},
                          {"ts", utils::us_since_start(event->stop)}};

    fprintf(file, "\t%s,\n", end.dump().c_str());
}

} // namespace ncclsee::v4::tracer::common
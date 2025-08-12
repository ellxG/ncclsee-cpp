#pragma once

#include "ncclsee/v4/events/event.hpp"

#include "ncclsee/utils/utils.hpp"

namespace ncclsee::v4::tracer::common {

inline void print_start(const char *name, const char *category,
                        const EventBase *event, FILE *file,
                        const std::map<std::string, std::string> &args) {
    fprintf(file,
            "\t{"
            "\"name\": \"%s\", "
            "\"cat\": \"%s\", "
            "\"ph\": \"b\", "
            "\"id\": %lu, "
            "\"pid\": %d, "
            "\"tid\": %d, "
            "\"ts\": %ld, "
            "\"args\": { "
            "\"devId\": %d, "
            "\"opId\": %lu, "
            "\"rank\": %d",
            name,                                //
            category,                            //
            event->pool_idx,                     //
            getpid(),                            //
            gettid(),                            //
            utils::us_since_start(event->start), //
            utils::device_id(),                  //
            event->operation_id,                 //
            event->rank                          //
    );

    if (not args.empty()) {
        fprintf(file, ", ");
        for (auto it = args.begin(); it != args.end(); ++it) {
            const auto &[key, value] = *it;
            fprintf(file, "\"%s\": \"%s\"", key.c_str(), value.c_str());
            if (std::next(it) != args.end()) {
                fprintf(file, ", ");
            }
        }
    }
    fprintf(file, " }},\n");
}

inline void print_start(const char *name, const char *category,
                        const EventBase *event, FILE *file) {
    static const std::map<std::string, std::string> empty_args;
    print_start(name, category, event, file, empty_args);
}

inline void print_end(const char *name, const char *category,
                      const EventBase *event, FILE *file) {
    fprintf(file,
            "\t{"
            "\"name\": \"%s\", "
            "\"cat\": \"%s\", "
            "\"ph\": \"e\", "
            "\"id\": %lu, "
            "\"pid\": %d, "
            "\"tid\": %d, "
            "\"ts\": %ld, "
            "\"args\": { "
            "\"devId\": %d, "
            "\"opId\": %lu, "
            "\"rank\": %d "
            " }},\n",
            name,                               //
            category,                           //
            event->pool_idx,                    //
            getpid(),                           //
            gettid(),                           //
            utils::us_since_start(event->stop), //
            utils::device_id(),                 //
            event->operation_id,                //
            event->rank                         //
    );
}
} // namespace ncclsee::v4::tracer::common
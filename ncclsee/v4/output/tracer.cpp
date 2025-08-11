#include "ncclsee/v4/output/tracer.hpp"

#include <filesystem>

#include "ncclsee/v4/output/output.hpp"

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/types.hpp"

namespace ncclsee::v4::tracer {
namespace fs = std::filesystem;

namespace details {
static const auto TIME_START = time_point_t::clock::now();
const auto to_ns(const time_point_t &t) {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(t - TIME_START)
        .count();
}

void write_header(FILE *f) { fprintf(f, "[\n"); }

void write_tailer(FILE *f) { fprintf(f, "]\n"); }

inline auto get_file() {
    static const auto close_file = [](FILE *f) {
        if (f) {
            write_tailer(f);
            fclose(f);
        }
    };

    static std::unique_ptr<FILE, decltype(close_file)> file(nullptr,
                                                            close_file);
    if (!file) {
        const fs::path dir{NCCLSEE_OUTPUT_PATH};
        if (!fs::exists(dir)) {
            fs::create_directory(dir);
        }
        const auto full_path = fs::absolute(dir) / NCCLSEE_OUTPUT_FILE;
        FILE *f = fopen(full_path.c_str(), "w");
        if (!f) {
            throw std::runtime_error("Failed to open file");
        }
        file.reset(f);
        write_header(file.get());
        logger::info("Output file created: {}", full_path.string());
    }
    return file.get();
}

inline void write_group_start(const Group &g, FILE *file) {
    fprintf(file,
            "{"
            "\"name\": \"%s\", "
            "\"cat\": \"GROUP\", "
            "\"ph\": \"b\", "
            "\"id\": %lu, "
            "\"pid\": %d, "
            "\"tid\": %d, "
            "\"ts\": %ld, "
            "},\n",
            "Group", g.operation_id, getpid(), utils::device_id(),
            to_ns(g.start));
}

inline void write_group_end(const Group &g, FILE *file) {
    fprintf(file,
            "{"
            "\"name\": \"%s\", "
            "\"cat\": \"GROUP\", "
            "\"ph\": \"e\", "
            "\"id\": %lu, "
            "\"pid\": %d, "
            "\"tid\": %d, "
            "\"ts\": %ld"
            "},\n",
            "Group", g.operation_id, getpid(), 1, to_ns(g.stop));
}

inline void write_coll_start(const Collective &c, FILE *file) {
    fprintf(file,
            "{"
            "\"name\": \"%s\", "
            "\"cat\": \"COLL\", "
            "\"ph\": \"b\", "
            "\"id\": %lu, "
            "\"pid\": %d, "
            "\"tid\": %d, "
            "\"ts\": %ld, "
            "\"args\": {"
            "\"SeqNum\": %lu, "
            "\"Rank\": %d, "
            "\"Count\": %lu, "
            "\"Datatype\": \"%s\", "
            "\"Algorithm\": \"%s\", "
            "\"Protocol\": \"%s\", "
            "\"nChannels\": %d}"
            "},\n",
            c.coll.func, c.operation_id, getpid(), 1, to_ns(c.start),
            c.coll.seqNumber, c.rank, c.coll.count, c.coll.datatype,
            c.coll.algo, c.coll.proto, c.coll.nChannels);
}

inline void write_coll_end(const Collective &c, FILE *file) {
    fprintf(file,
            "{"
            "\"name\": \"%s\", "
            "\"cat\": \"COLL\", "
            "\"ph\": \"e\", "
            "\"id\": %lu, "
            "\"pid\": %d, "
            "\"tid\": %d, "
            "\"ts\": %ld"
            "},\n",
            c.coll.func, c.operation_id, getpid(), 1, to_ns(c.stop));
}

inline void write_coll(const Collective *c, FILE *file) {
    write_coll_start(*c, file);

    for (const auto &child : c->children) {
        write_event(child);
    }

    write_coll_end(*c, file);
}

inline void write_group(const Group *g, FILE *file) {
    write_group_start(*g, file);

    for (const auto &child : g->children) {
        write_event(child);
    }

    write_group_end(*g, file);
}

inline void write_event(const EventBase *event, FILE *file) {
    switch (event->type) {
    case ncclProfileGroup:
        write_group(static_cast<const Group *>(event), file);
    case ncclProfileColl:
        write_coll(static_cast<const Collective *>(event), file);
    default:
        logger::warn("Event type not recognized or not implemented yet");
    }
}
} // namespace details

void write_event(const EventBase *event) {
    details::write_event(event, details::get_file());
}

} // namespace ncclsee::v4::tracer
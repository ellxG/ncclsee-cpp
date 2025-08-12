#include "tracer.hpp"

#include "events/p2p.hpp"

#include <filesystem>

#include "ncclsee/v4/output/output.hpp"
#include "ncclsee/v4/output/tracer/events/events.hpp"

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/types.hpp"

namespace ncclsee::v4::tracer {
namespace fs = std::filesystem;

namespace details {

static const auto TIME_START = time_point_t::clock::now();

auto to_ns(const time_point_t &t) {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(t - TIME_START)
        .count();
}

void write_header(FILE *f) {
    fprintf(f, "{\n"                    // Start of the JSON object
               "\"traceEvents\": [\n"); // Start of the traceEvents array
}

void write_tailer(FILE *f) {
    fprintf(f, "\t{}\n"                        // Empty event to close the trace
               "],\n"                          // Close traceEvents array
               "\"displayTimeUnit\": \"ns\"\n" // Specify time unit
               "}");                           // Close the JSON object
}

inline auto get_file() {
    static const auto close_file = [](FILE *f) {
        if (f) {
            write_tailer(f);
            fclose(f);
            logger::info("Output file closed.");
        }
    };

    static std::unique_ptr<FILE, decltype(close_file)> file(nullptr,
                                                            close_file);
    if (!file) {
        const fs::path dir{NCCLSEE_OUTPUT_PATH};
        if (!fs::exists(dir)) {
            fs::create_directory(dir);
        }
        const auto full_path =
            fs::absolute(dir) / (NCCLSEE_OUTPUT_FILE + ".json");
        FILE *f = fopen(full_path.c_str(), "w");
        if (!f) {
            throw std::runtime_error("Failed to open file: " +
                                     full_path.string());
        }
        file.reset(f);
        write_header(file.get());
        logger::info("Output file created: {}", full_path.string());
    }
    return file.get();
}

} // namespace details

inline void write_event(const EventBase *event, FILE *file) {
    switch (event->type) {
    case ncclProfileGroup:
        group::write(dynamic_cast<const Group *>(event), file);
        break;
    case ncclProfileColl:
        collective::write(dynamic_cast<const Collective *>(event), file);
        break;
    case ncclProfileP2p:
        p2p::write(dynamic_cast<const P2P *>(event), file);
        break;
    case ncclProfileProxyOp:
        proxyOp::write(dynamic_cast<const ProxyOp *>(event), file);
        break;
    case ncclProfileProxyStep:
        proxyStep::write(dynamic_cast<const ProxyStep *>(event), file);
        break;
    case ncclProfileProxyCtrl:
        proxyCtrl::write(dynamic_cast<const ProxyCtrl *>(event), file);
        break;
    case ncclProfileKernelCh:
        kernelCh::write(dynamic_cast<const KernelCh *>(event), file);
        break;
    default:
        logger::warn("Event type {} not recognized or not implemented yet",
                     event->type);
    }
}

void write_event(const EventBase *event) {
    write_event(event, details::get_file());
}

} // namespace ncclsee::v4::tracer
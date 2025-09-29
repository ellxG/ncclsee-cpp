#pragma once

#include <mutex>
#include <utility>

#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::tracer {

class Tracer {
    std::filesystem::path file_;

    mutable std::mutex mtx_;

    void write_header(FILE *f) const {
        logger::info("Writing tracing data to {}", file_.string());
        fprintf(f, "{\n"                    // Start of the JSON object
                   "\"traceEvents\": [\n"); // Start of the traceEvents array
    }

    void write_tailer(FILE *f) const {
        fprintf(f, "\t{}\n" // Empty event to close the trace
                   "]\n"    // Close traceEvents array
                   "}");    // Close the JSON object
        logger::info("Tracing data written to {}", file_.string());
    }

    void write(const EventBase *event, FILE *file) const;

    void write(const Group *event, FILE *file) const;
    void write(const Collective *event, FILE *file) const;
    void write(const P2P *event, FILE *file) const;
    void write(const ProxyOp *event, FILE *file) const;
    void write(const ProxyStep *event, FILE *file) const;
    void write(const ProxyCtrl *event, FILE *file) const;
    void write(const KernelCh *event, FILE *file) const;

  public:
    Tracer(std::filesystem::path file) : file_(std::move(file)) {
        write_header(File(file_).get());
    }

    ~Tracer() { write_tailer(File(file_).get()); }

    void write(const EventBase *event) const {
        std::lock_guard lock(mtx_);
        write(event, File(file_).get());
    }
};

} // namespace ncclsee::v4::tracer
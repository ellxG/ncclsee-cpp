#include "ncclsee/core/output/printer.hpp"
#include "ncclsee/core/version.hpp"
#include "ncclsee/core/output/printer_version.hpp"

namespace ncclsee::core::output {
void Printer::write_event_trace(const EventBase* event) {
  if (!tracer_) {
    tracer_ = std::make_unique<version::tracer::Tracer>(tracer_output_file_, info);
  }
  tracer_->write(event);
}

void Printer::write_event_profiler(const EventBase* event) {
  if (!profiler_) {
    profiler_ = std::make_unique<version::profiler::Profiler>(profiler_output_file_, info);
  }
  profiler_->add_entry(event);
}
}
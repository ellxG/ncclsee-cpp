#pragma once

#include "ncclsee/v4/events/event.hpp"

namespace ncclsee::v4::tracer {

void write_event(const EventBase *event, FILE *file);
void write_event(const EventBase *event);

} // namespace ncclsee::v4::tracer
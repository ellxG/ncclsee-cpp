#include "event_base.hpp"

#include <atomic>

namespace ncclsee::core {

EventBase::EventBase(
  const EventDescr_t& descr,
  id_t event_id,
  [[maybe_unused]] std::atomic<id_t>& global_id_ref,
  uint64_t start_time)
: EventDescr_t(descr),
  event_id(event_id),
  start_time(start_time),
  stop_time(start_time),
  stopped(false){
  const auto parent = static_cast<EventBase*>(this->parentObj);

  //TODO handle global ID
  global_id = parentObj ? parent->global_id : global_id_ref.fetch_add(1, std::memory_order_relaxed);
}

} // namespace ncclsee::core
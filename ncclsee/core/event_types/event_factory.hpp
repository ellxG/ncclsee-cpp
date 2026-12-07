#pragma once

#include "ncclsee/core/event_types/base/event_base.hpp"
#include "ncclsee/core/output/printer.hpp"
#include "ncclsee/core/version.hpp"

namespace ncclsee::core {

template <typename EventType>
struct EventFactory {
  std::atomic<id_t>& next_id_global;
  std::atomic<id_t> next_id{0};

  EventFactory(std::atomic<id_t>& next_id_global)
      :
        next_id_global(next_id_global) {}

  auto createEvent(void** eHandle, EventDescr_t* eDescr, uint64_t start_time) ->
    EventType* {
    auto* parent = static_cast<EventBase*>(eDescr->parentObj);
    if (!parent) {
      NCCLSEE_LOG_TRACE("{} Generic Event. Parent NULL. Event dropped.",
      type_to_str(eDescr->type));
      *eHandle = nullptr;
      return nullptr;
    }

    auto event = std::make_unique<EventType>(
        *eDescr,
        next_id.fetch_add(1, std::memory_order_relaxed),
        next_id_global,
        start_time);

    EventType* raw_ptr = event.get();
    const auto [it, success] = parent->children.emplace(std::move(event));
    if (!success) {
      NCCLSEE_LOG_ERROR("Event start failed to emplace event of type {}",
      type_to_str(eDescr->type));
      *eHandle = nullptr;
      return nullptr; // unique_ptr cleans up automatically
    }

    *eHandle = raw_ptr;
    NCCLSEE_LOG_TRACE("Event created (rank: {}, op. id: {}, type: {})", raw_ptr->rank,
                      raw_ptr->global_id, type_to_str(raw_ptr->type));
    return raw_ptr;
  }
};

}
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

  auto createEvent(void** eHandle, EventDescr_t* eDescr, watch_version::Stopwatch watch)-> EventType& {
    // TODO: Factories currently allocate heap memory on the critical path
    auto* event = new EventType(
      *eDescr,
      next_id.fetch_add(1, std::memory_order_relaxed),
      next_id_global,
      watch);

    if (!event) {
      throw std::runtime_error("Failed to create event of type " +
                                std::to_string(eDescr->type));
    }
    NCCLSEE_LOG_TRACE("Created event: {}", type_to_str(eDescr->type));

    const auto parent = static_cast<EventBase*>(eDescr->parentObj);
    if (!parent) {
      // TODO consider to emplace event without a parent here
      NCCLSEE_LOG_TRACE("{} Generic Event. Parent NULL. Event dropped.", type_to_str(eDescr->type));
    } else {
      const auto& [it, success] = parent->children.emplace(std::unique_ptr<EventBase>(event));
      if (!success) {
        NCCLSEE_LOG_ERROR("Event start failed to emplace event of type {}", type_to_str(eDescr->type));
      } else {
        *eHandle = event;
        NCCLSEE_LOG_TRACE("Event added to pool (rank: {}, op. id: {}, type: {})", event->rank,
                      event->global_id, type_to_str(event->type));
      }
    }
    return *event;
  }
};

}
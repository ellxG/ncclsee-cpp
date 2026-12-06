#pragma once

#include "ncclsee/core/output/printer.hpp"
#include "ncclsee/core/version.hpp"
#include "ncclsee/utils/EventPool.hpp"

namespace ncclsee::core {
static constexpr size_t DEFAULT_POOL_SIZE = 65536;

static auto NCCLSEE_POOL_SIZE_ENV = "NCCLSEE_POOL_SIZE";

static const size_t NCCLSEE_POOL_SIZE = []() {
  size_t pool_size = DEFAULT_POOL_SIZE;

  const char* env_size = std::getenv(NCCLSEE_POOL_SIZE_ENV);

  if (env_size != nullptr) {
    try {
      pool_size = std::stoul(env_size);
    } catch ([[maybe_unused]] const std::exception& e) {
      NCCLSEE_LOG_WARN("Invalid value for {}: {}. Using default size {}.", NCCLSEE_POOL_SIZE_ENV,
                   env_size, DEFAULT_POOL_SIZE);
    }
  }

  NCCLSEE_LOG_DEBUG("Event pool size: {}", pool_size);

  return pool_size;
}();

template <typename EventType>
struct EventRegistry {
  EventPool<EventType> event_pool;
  std::atomic<id_t>& next_id_global;
  std::atomic<id_t> next_id{0};

  EventRegistry(std::atomic<id_t>& next_id_global, output::Printer& printer)
      :
        event_pool(NCCLSEE_POOL_SIZE,
          [&printer](
            [[maybe_unused]] const size_t idx, const EventType& event) -> FlushDecision  {
              if (not event.is_complete()) {
                return FlushDecision::Keep;
              }
              printer.write_event(&event);
              return FlushDecision::Remove;
            }),
        next_id_global(next_id_global) {}

  auto createEvent(void** eHandle, EventDescr_t* eDescr, watch_version::Stopwatch watch) -> EventType& {
    const auto [idx, it, success] = event_pool.emplace(
      *eDescr, next_id.fetch_add(1, std::memory_order_relaxed), next_id_global, std::move(watch));

    if (!success) {
      NCCLSEE_LOG_ERROR("createEvent failed to emplace event of type {}", type_to_str(eDescr->type));
    }

    auto& event = it->second;
    *eHandle = &event;

    NCCLSEE_LOG_TRACE("Event added to pool (rank: {}, op. id: {}, type: {})", event.rank,
                  event.global_id, event.type);

    return event;
  }
};

}
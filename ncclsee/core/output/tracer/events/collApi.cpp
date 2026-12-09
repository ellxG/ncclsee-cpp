#include <format>
#include <functional>

#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const CollApi* event, FILE* file) const {
  std::invoke([&]<typename T>(const T* e) {
    if constexpr (HasCollApi<T>) {
      const nlohmann::json args = {
          {"graphCaptured", e->collApi.graphCaptured},
      };

      const auto name = std::format("{} API", e->collApi.func ? e->collApi.func : "Coll");

      write_common(
          name.c_str(),
          "COLL_API",
          e,
          file,
          args,
          utils::gettid() * 100);

      for (const auto& child : e->children) {
        write(child.get(), file);
      }
    }
  }, event);
}

} // namespace ncclsee::core::tracer

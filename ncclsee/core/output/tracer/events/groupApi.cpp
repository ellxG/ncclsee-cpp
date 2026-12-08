#include <functional>

#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const GroupApi* event, FILE* file) const {
  std::invoke([&]<typename T>(const T* e) {
    if constexpr (HasGroupApi<T>) {
      const nlohmann::json args = {
          {"graphCaptured", e->groupApi.graphCaptured},
          {"groupDepth", e->groupApi.groupDepth},
      };

      write_common(
          "GroupApi",
          "GROUP_API",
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

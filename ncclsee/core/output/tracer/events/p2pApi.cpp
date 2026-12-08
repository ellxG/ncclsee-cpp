#include <functional>

#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const P2PApi* event, FILE* file) const {
  std::invoke([&]<typename T>(const T* e) {
    if constexpr (HasP2pApi<T>) {
      const nlohmann::json args = {
          {"graphCaptured", e->p2pApi.graphCaptured},
      };

      write_common(
          e->p2pApi.func ? e->p2pApi.func : "P2PApi",
          "P2P_API",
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

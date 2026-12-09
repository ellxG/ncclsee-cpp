#include <functional>

#include "ncclsee/core/output/tracer/tracer.hpp"
#include "ncclsee/core/output/tracer/events/common.hpp"

namespace ncclsee::core::tracer {

void Tracer::write(const CeCollective *event, FILE *file) const {
  std::invoke([&]<typename T>(const T *e) {
    if constexpr (HasCeColl<T>) {
      const nlohmann::json args = {
        {"datatype", e->ceColl.datatype},
        {"sync strategy", e->ceColl.syncStrategy},
        {"batch size", e->ceColl.batchSize},
        {"number of batches", e->ceColl.numBatches}
      };

      write_common(
        e->ceColl.func,
        "CE COLL",
        e,
        file,
        args,
        utils::gettid() * 100);
    }
  }, event);
}

} // namespace ncclsee::core::tracer
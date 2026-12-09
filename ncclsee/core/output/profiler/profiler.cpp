#include "ncclsee/core/output/profiler/profiler.hpp"
#include "ncclsee/core/context.hpp"
#include "ncclsee/utils/types.hpp"
#include "ncclsee/utils/utils.hpp"

namespace ncclsee::core::profiler {

Profiler::~Profiler() {
  const File file(file_);
  write_header(file.get());

  for (const auto& [key, value] : table_) {
    fprintf(file.get(), "%d,%d,%s,%s,%s,%s,%zu,%s,%zu,%.6f\n", //
            key.n_ranks, key.n_nodes, utils::comm_hash_to_str(key.commId).c_str(),
            key.comm_name ? key.comm_name : "unnamed", key.type.data(), key.operation.data(),
            key.count, key.datatype.data(), value.n_operations,
            static_cast<double>(value.seconds) * 1e-9);
  }
  NCCLSEE_LOG_INFO("Profiling data written to {}", file_.string());
}

void Profiler::add_entry(const Key& key, const Value& value) {
  if (const auto it = table_.find(key); it != table_.end()) {
    it->second += value;
  } else {
    table_[key] = value;
  }
}

void Profiler::add_entry(const Collective* coll) {
  add_entry(Key{
      .comm_name = info_.comm_name,
      .commId = info_.commId,
      .n_nodes = info_.n_nodes,
      .n_ranks = info_.n_ranks,
      .type = "SM",
      .operation = coll->coll.func,
      .count = coll->coll.count,
      .datatype = coll->coll.datatype},
            Value{
      .n_operations = 1,
      .seconds = coll->runtime()}
  );
}

void Profiler::add_entry(const P2P* p2p) {
  add_entry(Key{
      .comm_name = info_.comm_name,
      .commId = info_.commId,
      .n_nodes = info_.n_nodes,
      .n_ranks = info_.n_ranks,
      .type = "SM",
      .operation = p2p->p2p.func,
      .count = p2p->p2p.count,
      .datatype = p2p->p2p.datatype},
            Value{
      .n_operations = 1,
      .seconds = p2p->runtime() }
  );
}

void Profiler::add_entry(const EventBase* event) {
  // static_cast is safe here (logic)
  switch (static_cast<uint64_t>(event->type)) {
    case ncclProfileGroup:
      add_entry(static_cast<const Group*>(event));
      break;
    case ncclProfileColl:
      add_entry(static_cast<const Collective*>(event));
      break;
    case ncclProfileP2p:
      add_entry(static_cast<const P2P*>(event));
      break;
    case ncclProfileCeColl:
      add_entry(static_cast<const CeCollective*>(event));
      break;
    default:

      NCCLSEE_LOG_TRACE("Ignoring event of type {}",type_to_str(event->type));
  }
}

void Profiler::add_entry(const Group *group) {
  for (const auto &child : group->children) {
    add_entry(child.get());
  }
}

void Profiler::add_entry(const CeCollective* ce_coll) {
  std::invoke([&]<typename T>(const T* e) {
    if constexpr (HasCeColl<T>) {
      add_entry(Key{
          .comm_name = info_.comm_name,
          .commId = info_.commId,
          .n_nodes = info_.n_nodes,
          .n_ranks = info_.n_ranks,
          .type = "CE",
          .operation = e->ceColl.func,
          .count = e->ceColl.count,
          .datatype = e->ceColl.datatype},
                Value{
          .n_operations = 1,
          .seconds = e->runtime()}
      );
    }
  }, ce_coll);
}

} // namespace ncclsee::core::profiler
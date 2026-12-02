#include "ncclsee/core/output/profiler/profiler.hpp"
#include "ncclsee/core/context.hpp"
#include "ncclsee/utils/types.hpp"
#include "ncclsee/utils/utils.hpp"

namespace ncclsee::core::profiler {

Profiler::~Profiler() {
  const File file(file_);
  write_header(file.get());

  for (const auto& [key, value] : table_) {
    const double mean = value.seconds / value.n_operations;
    const double mean_of_squares = value.seconds_squared / value.n_operations;
    fprintf(file.get(), "%d,%d,%s,%s,%s,%zu,%s,%zu,%.6f,%.6f\n", //
            key.n_ranks, key.n_nodes, utils::comm_hash_to_str(key.commId).c_str(),
            key.comm_name ? key.comm_name : "unnamed", key.operation.data(), key.count,
            key.datatype.data(), value.n_operations, value.seconds,
            mean_of_squares - (mean * mean));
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
      .operation = coll->coll.func,
      .count = coll->coll.count,
      .datatype = coll->coll.datatype},
            Value{
      .n_operations = 1,
      .seconds = coll->runtime(),
      .seconds_squared = coll->runtime() * coll->runtime()}
  );
}

void Profiler::add_entry(const P2P* p2p) {
  add_entry(Key{
      .comm_name = info_.comm_name,
      .commId = info_.commId,
      .n_nodes = info_.n_nodes,
      .n_ranks = info_.n_ranks,
      .operation = p2p->p2p.func,
      .count = p2p->p2p.count,
      .datatype = p2p->p2p.datatype},
            Value{
      .n_operations = 1,
      .seconds = p2p->runtime(),
      .seconds_squared = p2p->runtime() * p2p->runtime()}
  );
}

void Profiler::add_entry(const EventBase* event) {
  switch (event->type) {
    case ncclProfileColl:
      add_entry(dynamic_cast<const Collective*>(event));
      break;
    case ncclProfileP2p:
      add_entry(dynamic_cast<const P2P*>(event));
      break;

    default:
      NCCLSEE_LOG_TRACE("Ignoring event of type {}", type_to_str(event->type));
  }
}

void Profiler::add_entry(const Group *group) {
  for (const auto &child : group->children) {
    add_entry(child.get());
  }
}

void Profiler::add_entry(const CeCollective* ce_coll) {
  add_entry(Key{
      .comm_name = info_.comm_name,
      .commId = info_.commId,
      .n_nodes = info_.n_nodes,
      .n_ranks = info_.n_ranks,
      .operation = ce_coll->ceColl.func,
      .count = ce_coll->ceColl.count,
      .datatype = ce_coll->ceColl.datatype},
            Value{
      .n_operations = 1,
      .seconds = ce_coll->runtime(),
      .seconds_squared = ce_coll->runtime() * ce_coll->runtime()}
  );
}

} // namespace ncclsee::core::profiler
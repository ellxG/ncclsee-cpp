#include "ncclsee/v4/output/profiler/profiler.hpp"

#include <ncclsee/v4/events/context.hpp>

namespace ncclsee::v4::profiler {

Profiler::~Profiler() {
    const File file(file_);
    write_header(file.get());
    for (const auto &[key, value] : table_) {
        fprintf(file.get(), "%d,%d,%s,%s,%s,%zu,%s,%zu,%.6f\n", //
                key.n_ranks, key.n_nodes,
                utils::comm_hash_to_str(key.comm_hash).c_str(),
                key.comm_name ? key.comm_name : "unnamed", key.operation.data(),
                key.count, key.datatype.data(), value.n_operations,
                value.seconds);
    }
    logger::info("Profiling data written to {}", file_.string());
}

void Profiler::add_entry(const EventBase *event) {
    switch (event->type) {
    case ncclProfileGroup:
        add_entry(dynamic_cast<const Group *>(event));
        break;
    case ncclProfileColl:
        add_entry(dynamic_cast<const Collective *>(event));
        break;
    case ncclProfileP2p:
        add_entry(dynamic_cast<const P2P *>(event));
        break;
    default:
        logger::trace("Ignoring event of type {}", type_to_str(event->type));
    }
}

void Profiler::add_entry(const Key &key, const Value &value) {
    if (const auto it = table_.find(key); it != table_.end()) {
        it->second += value;
    } else {
        table_[key] = value;
    }
}

void Profiler::add_entry(const Group *group) {
    for (const auto &child : group->children) {
        add_entry(child.get());
    }
}

void Profiler::add_entry(const Collective *coll) {
    const auto ctx = coll->ctx;
    add_entry(
        // Key
        {ctx->comm_name, ctx->comm_hash, ctx->n_nodes, ctx->n_ranks,
         coll->coll.func, coll->coll.count, coll->coll.datatype},
        // Value
        {1, coll->runtime()});
}

void Profiler::add_entry(const P2P *p2p) {
    add_entry(
        // Key
        {p2p->ctx->comm_name, p2p->ctx->comm_hash, p2p->ctx->n_nodes,
         p2p->ctx->n_ranks, p2p->p2p.func, p2p->p2p.count, p2p->p2p.datatype},
        // Value
        {1, p2p->runtime()});
}

} // namespace ncclsee::v4::profiler
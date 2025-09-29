#pragma once

#include <filesystem>
#include <fstream>
#include <functional>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>

#include <ncclsee/v4/events/context.hpp>
#include <ncclsee/v4/events/event.hpp>

#include <ncclsee/v4/output/output.hpp>

namespace ncclsee::v4::profiler {

struct Key {
    const char *comm_name;
    uint64_t comm_hash;
    int n_nodes;
    int n_ranks;
    std::string_view operation;
    std::size_t size;
    std::string_view datatype;

    [[nodiscard]] auto to_str() const {
        static constexpr auto EXPECTED_SIZE = 128;
        std::string s;
        s.reserve(EXPECTED_SIZE);
        s += utils::comm_hash_to_str(comm_hash);
        s += std::to_string(n_ranks);
        s += std::to_string(n_nodes);
        s += std::to_string(comm_hash);
        s += operation;
        s += std::to_string(size);
        s += datatype;
        return s;
    }

    friend bool operator==(const Key &lhs, const Key &rhs) {
        return lhs.operation == rhs.operation && lhs.size == rhs.size &&
               lhs.datatype == rhs.datatype;
    }
};

struct KeyHash {
    std::size_t operator()(const Key &k) const {
        return std::hash<std::string>()(k.to_str());
    }
};

struct Value {
    size_t n_operations = 0;
    double seconds = 0.0;

    auto operator+=(const Value &rhs) -> Value & {
        n_operations += rhs.n_operations;
        seconds += rhs.seconds;
        return *this;
    }

    friend auto operator+(Value lhs, const Value &rhs) -> Value {
        lhs += rhs;
        return lhs;
    }
};

class Profiler {
    std::filesystem::path file_;

    std::unordered_map<const Key, Value, KeyHash> table_;

    std::mutex mtx_;

  public:
    Profiler() = delete;

    Profiler(std::filesystem::path file) : file_(std::move(file)) {}

    ~Profiler() {
        const File file(file_);
        write_header(file.get());
        for (const auto &[key, value] : table_) {
            fprintf(file.get(), "%d,%d,%s,%s,%s,%zu,%s,%zu,%.6f\n", //
                    key.n_ranks, key.n_nodes,
                    utils::comm_hash_to_str(key.comm_hash).c_str(),
                    key.comm_name ? key.comm_name : "unnamed",
                    key.operation.data(), key.size, key.datatype.data(),
                    value.n_operations, value.seconds);
        }
        logger::info("Profiling data written to {}", file_.string());
    }

    void add_entry(const EventBase *event) {
        std::lock_guard lock(mtx_);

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
            logger::trace("Ignoring event of type {}",
                          type_to_str(event->type));
        }
    }

  private:
    void add_entry(const Key &key, const Value &value) {
        if (const auto it = table_.find(key); it != table_.end()) {
            it->second += value;
        } else {
            table_[key] = value;
        }
    }

    void add_entry(const Group *group) {
        for (const auto &child : group->children) {
            add_entry(child.get());
        }
    }

    void add_entry(const Collective *coll) {
        const auto ctx = coll->ctx;
        add_entry(
            // Key
            {ctx->comm_name, ctx->comm_hash, ctx->n_nodes, ctx->n_ranks,
             coll->coll.func, coll->coll.count, coll->coll.datatype},
            // Value
            {1, coll->runtime()});
    }

    void add_entry(const P2P *p2p) {
        add_entry(
            // Key
            {p2p->ctx->comm_name, p2p->ctx->comm_hash, p2p->ctx->n_nodes,
             p2p->ctx->n_ranks, p2p->p2p.func, p2p->p2p.count,
             p2p->p2p.datatype},
            // Value
            {1, p2p->runtime()});
    }

    static void write_header(FILE *f) {
        fprintf(f, "CommRanks,CommNodes,CommHash,CommName,Operation,Size,"
                   "Datatype,#Calls,Seconds\n");
    }
};

} // namespace ncclsee::v4::profiler
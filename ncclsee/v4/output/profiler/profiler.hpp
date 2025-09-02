#pragma once

#include <filesystem>
#include <fstream>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>

#include <ncclsee/v4/events/event.hpp>

#include <ncclsee/v4/output/output.hpp>

namespace ncclsee::v4::profiler {

struct Key {
    std::string_view operation;
    std::size_t size;
    std::string_view datatype;

    [[nodiscard]] auto to_str() const {
        static constexpr auto EXPECTED_SIZE = 128;
        std::string s;
        s.reserve(EXPECTED_SIZE);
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

struct KeyHash : std::unary_function<Key, std::size_t> {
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

  public:
    Profiler() = delete;

    Profiler(std::filesystem::path file) : file_(std::move(file)) {}

    ~Profiler() {
        const File file(file_);
        write_header(file.get());
        for (const auto &[key, value] : table_) {
            fprintf(file.get(), "%s,%zu,%s,%zu,%.6f\n", key.operation.data(),
                    key.size, key.datatype.data(), value.n_operations,
                    value.seconds);
        }
        logger::info("Profiling data written to {}", file_.string());
    }

    void add_entry(const EventBase *event) {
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
        add_entry({coll->coll.func, coll->coll.count, coll->coll.datatype},
                  {1, coll->runtime()});
    }

    void add_entry(const P2P *p2p) {
        add_entry({p2p->p2p.func, p2p->p2p.count, p2p->p2p.datatype},
                  {1, p2p->runtime()});
    }

    static void write_header(FILE *f) {
        fprintf(f, "Operation,Size,Datatype,#Calls,Seconds\n");
    }
};

} // namespace ncclsee::v4::profiler
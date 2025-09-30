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
    const char *comm_name;
    uint64_t comm_hash;
    int n_nodes;
    int n_ranks;
    std::string_view operation;
    std::size_t count;
    std::string_view datatype;

    [[nodiscard]] auto to_str() const {
        static constexpr auto EXPECTED_SIZE = 128;
        std::string s;
        s.reserve(EXPECTED_SIZE);
        s += std::to_string(comm_hash);
        s += ",";
        s += std::to_string(n_ranks);
        s += ",";
        s += std::to_string(n_nodes);
        s += ",";
        s += operation;
        s += ",";
        s += std::to_string(count);
        s += ",";
        s += datatype;
        return s;
    }

    friend bool operator==(const Key &lhs, const Key &rhs) {
        return lhs.operation == rhs.operation && lhs.count == rhs.count &&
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

  public:
    Profiler() = delete;

    Profiler(std::filesystem::path file) : file_(std::move(file)) {}

    ~Profiler();

    void add_entry(const EventBase *event);

  private:
    void add_entry(const Key &key, const Value &value);

    void add_entry(const Group *group);

    void add_entry(const Collective *coll);

    void add_entry(const P2P *p2p);

    static void write_header(FILE *f) {
        fprintf(f, "CommRanks,CommNodes,CommHash,CommName,Operation,Count,"
                   "Datatype,#Calls,Seconds\n");
    }
};

} // namespace ncclsee::v4::profiler
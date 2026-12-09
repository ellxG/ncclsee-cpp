#pragma once

#include "ncclsee/core/event_types/event_base.hpp"
#include "ncclsee/core/event_types/ce_coll/ce_coll.hpp"
#include "ncclsee/core/event_types/collective/collective.hpp"
#include "ncclsee/core/event_types/group/group.hpp"
#include "ncclsee/core/event_types/p2p/p2p.hpp"
#include "ncclsee/utils/types.hpp"

#include <filesystem>
#include <fstream>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>

namespace ncclsee::core::profiler {

struct Key {
  const char* comm_name;
  uint64_t commId;
  int n_nodes;
  int n_ranks;
  std::string_view type;
  std::string_view operation;
  std::size_t count;
  std::string_view datatype;

  [[nodiscard]] auto to_str() const {
    static constexpr auto EXPECTED_SIZE = 128;
    std::string s;
    s.reserve(EXPECTED_SIZE);
    s += std::to_string(commId);
    s += ',';
    s += std::to_string(n_ranks);
    s += ',';
    s += std::to_string(n_nodes);
    s += ',';
    s += type;
    s += ',';
    s += operation;
    s += ',';
    s += std::to_string(count);
    s += ',';
    s += datatype;
    return s;
  }

  friend bool operator==(const Key& lhs, const Key& rhs) {
    return lhs.type == rhs.type && lhs.operation == rhs.operation &&
           lhs.count == rhs.count && lhs.datatype == rhs.datatype;
  }
};

struct KeyHash {
  std::size_t operator()(const Key& k) const { return std::hash<std::string>()(k.to_str()); }
};

struct Value {
  size_t n_operations = 0;
  uint64_t seconds = 0;

  auto operator+=(const Value& rhs) -> Value& {
    n_operations += rhs.n_operations;
    seconds += rhs.seconds;
    return *this;
  }

  friend auto operator+(Value lhs, const Value& rhs) -> Value {
    lhs += rhs;
    return lhs;
  }
};

class Profiler {
  std::filesystem::path file_;

  std::unordered_map<const Key, Value, KeyHash> table_;
  Metadata info_;

public:
  Profiler() = delete;

  explicit Profiler(std::filesystem::path file, Metadata info)
  : file_(std::move(file)),
    info_(info) {}

  ~Profiler();

  void add_entry(const Key& key, const Value& value);
  void add_entry(const EventBase* event);

  void add_entry(const Collective* event);
  void add_entry(const P2P* event);
  void add_entry(const Group* event);
  void add_entry(const CeCollective* event);

  static void write_header(FILE* f) {
    fprintf(f, "CommRanks,CommNodes,CommHash,CommName,Type,Operation,Count,"
               "Datatype,#Calls,Seconds\n");
  }
};

} // namespace ncclsee::core::profiler
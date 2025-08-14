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
    size_t n_operations;
    double seconds;
};

class ProfilerTable {
    std::unordered_map<const Key, Value, KeyHash> table;

  public:
    ~ProfilerTable() {
        const auto file = get_file();

        for (const auto &[key, value] : table) {
            fprintf(file.get(), "%s,%zu,%s,%zu,%.6f\n", key.operation.data(),
                    key.size, key.datatype.data(), value.n_operations,
                    value.seconds);
        }

        const auto output_path = std::filesystem::path(NCCLSEE_OUTPUT_PATH) /
                                 (NCCLSEE_OUTPUT_FILE + ".csv");

        logger::info("Profiler data written to file: {}",
                     std::filesystem::absolute(output_path).string());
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
        if (const auto it = table.find(key); it != table.end()) {
            it->second.n_operations += value.n_operations;
            it->second.seconds += value.seconds;
        } else {
            table[key] = value;
        }
    }

    void add_entry(const Group *group) {
        if (!group)
            return;
        for (const auto &child : group->children) {
            add_entry(child);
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

    static auto get_file() -> std::unique_ptr<FILE, decltype(&fclose)> {
        namespace fs = std::filesystem;

        // Ensure the output directory exists
        const fs::path dir{NCCLSEE_OUTPUT_PATH};
        if (!fs::exists(dir)) {
            fs::create_directory(dir);
        }
        const auto full_path =
            fs::absolute(dir) / (NCCLSEE_OUTPUT_FILE + ".csv");

        std::unique_ptr<FILE, decltype(&fclose)> file(
            fopen(full_path.c_str(), "w"), &fclose);

        if (!file) {
            throw std::runtime_error("Failed to open file: " +
                                     full_path.string());
        }

        write_header(file.get());
        logger::info("Output file created: {}", full_path.string());

        return file;
    }
};

} // namespace ncclsee::v4::profiler
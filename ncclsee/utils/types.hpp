#pragma once

#include <chrono>
#include <filesystem>

#include "ncclsee/utils/logger.hpp"

namespace ncclsee {
using op_type_t = uint8_t; // Values in <nccl/profiler.h> enum

using ref_count_t = std::size_t;
using id_t = std::size_t;

using clock_t = std::chrono::system_clock;
using time_point_t = std::chrono::time_point<clock_t>;

class File {
    std::filesystem::path path_;
    std::unique_ptr<FILE, decltype(&fclose)> file_;

  public:
    File(const std::filesystem::path &path)
        : path_(path), file_(nullptr, &fclose) {
        namespace fs = std::filesystem;

        const auto abs_path = fs::absolute(path);

        if (fs::exists(abs_path)) {
            file_.reset(fopen(abs_path.c_str(), "a"));
            logger::debug("File opened: {}", abs_path.string());
            return;
        }

        const auto dir = abs_path.parent_path();
        if (not fs::exists(dir)) {
            fs::create_directories(dir);
        }
        file_.reset(fopen(abs_path.c_str(), "w"));
        logger::debug("File opened: {}", abs_path.string());
    }

    ~File() { logger::debug("File closed: {}", path_.string()); }

    [[nodiscard]] auto path() const { return path_; }

    [[nodiscard]] auto get() const -> FILE * { return file_.get(); }
};

} // namespace ncclsee
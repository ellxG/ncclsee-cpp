#pragma once

#include <filesystem>

namespace ncclsee::core::output {

auto json_file_path(uint64_t comm_hash) -> std::filesystem::path;
auto csv_file_path(uint64_t comm_hash) -> std::filesystem::path;

auto json_file_path_ID(uint64_t commId) -> std::filesystem::path;
auto csv_file_path_ID(uint64_t commId) -> std::filesystem::path;
} // namespace ncclsee::core::output
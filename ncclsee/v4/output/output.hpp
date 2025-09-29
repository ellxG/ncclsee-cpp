#pragma once

#include <filesystem>

namespace ncclsee::v4::output {

auto json_file_path(const uint64_t comm_hash) -> std::filesystem::path;
auto csv_file_path(const uint64_t comm_hash) -> std::filesystem::path;

} // namespace ncclsee::v4::output
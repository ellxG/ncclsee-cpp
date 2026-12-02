#include "output.hpp"

#include "ncclsee/utils/utils.hpp"

namespace ncclsee::core::output {

namespace {
// Default file format: ncclsee_{hostname}_{date}_{device_id}
const auto DATE_STR =
    utils::time_point_to_fmt(time_point_system_t::clock::now(), "%Y%m%d_%H%M%S");

const auto DEFAULT_OUTPUT_FILE =
    "ncclsee_" + utils::hostname() + "_" + std::to_string(utils::getpid()) + "_" +
    std::to_string(utils::gettid()) + "_" + utils::device_id_str();

const auto DEFAULT_OUTPUT_PATH = "./ncclsee_" + DATE_STR;

constexpr auto NCCLSEE_OUTPUT_FILE_ENV = "NCCLSEE_OUTPUT_FILE";
constexpr auto NCCLSEE_OUTPUT_PATH_ENV = "NCCLSEE_OUTPUT_DIR";

const auto NCCLSEE_OUTPUT_FILE = []() {
  if (const char* env_file = std::getenv(NCCLSEE_OUTPUT_FILE_ENV); env_file != nullptr) {
    return std::string(env_file) + "_" + std::to_string(utils::getpid()) + "_" +
           std::to_string(utils::gettid()) + "_" + utils::device_id_str();
  }
  return DEFAULT_OUTPUT_FILE;
}();

const auto NCCLSEE_OUTPUT_PATH = []() {
  if (const char* env_path = std::getenv(NCCLSEE_OUTPUT_PATH_ENV); env_path != nullptr) {
    return std::string(env_path);
  }
  return DEFAULT_OUTPUT_PATH;
}();

} // namespace

auto json_file_path(const uint64_t comm_hash) -> std::filesystem::path {
  return std::filesystem::path(NCCLSEE_OUTPUT_PATH) /
         ("comm_" + utils::comm_hash_to_str(comm_hash)) / (NCCLSEE_OUTPUT_FILE + ".json");
}

auto csv_file_path(const uint64_t comm_hash) -> std::filesystem::path {
  return std::filesystem::path(NCCLSEE_OUTPUT_PATH) /
         ("comm_" + utils::comm_hash_to_str(comm_hash)) / (NCCLSEE_OUTPUT_FILE + ".csv");
}

auto json_file_path_ID(const uint64_t commId) -> std::filesystem::path {
  return std::filesystem::path(NCCLSEE_OUTPUT_PATH) / ("commID_" + std::to_string(commId)) /
         (NCCLSEE_OUTPUT_FILE + ".json");
}

auto csv_file_path_ID(const uint64_t commId) -> std::filesystem::path {
  return std::filesystem::path(NCCLSEE_OUTPUT_PATH) / ("commID_" + std::to_string(commId)) /
         (NCCLSEE_OUTPUT_FILE + ".csv");
}

} // namespace ncclsee::core::output
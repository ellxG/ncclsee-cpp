#if NCCLSEE_ACTIVE_LOG_LEVEL < NCCLSEE_LOG_LEVEL_OFF

#include <spdlog/cfg/env.h>
#include <unistd.h>

#include "ncclsee/utils/logger.hpp"
#include "ncclsee/utils/utils.hpp"

namespace ncclsee {
// TODO
const int ncclsee_init_logger = []() {
  // Change the default log level to error
  // (from [trace, debug, info, warn, error, critical])
  spdlog::set_level(spdlog::level::err);

  // Change the default format to include the device ID and hostname
  const auto device_id = utils::device_id_str();
  const auto hostname = utils::hostname();

  spdlog::set_pattern(spdlog::fmt_lib::format("%^[%Y-%m-%d %H:%M:%S.%e] [host: {}] [PID/TID: "
                                              "{}/{}] [device: {}] [NCCLSEE]%$ %v",
                                              hostname, utils::getpid(), utils::gettid(),
                                              device_id));

  // Load environment variable for log level
  spdlog::cfg::load_env_levels("NCCLSEE_LOG_LEVEL");

  return 0;
}();

} // namespace ncclsee
#endif
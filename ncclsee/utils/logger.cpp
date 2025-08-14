#include "ncclsee/utils/logger.hpp"

#include <spdlog/cfg/env.h>

#include "ncclsee/utils/utils.hpp"

namespace ncclsee {

const int ncclsee_init_logger = []() {
    // Change the default log level to error
    // (from [trace, debug, info, warn, error, critical])
    logger::set_level(spdlog::level::err);

    // Change the default format to include the device ID and hostname
    const auto device_id = utils::device_id_str();
    const auto hostname = utils::hostname();

    logger::set_pattern(logger::fmt_lib::format(
        "%^[%Y-%m-%d %H:%M:%S.%e] [host: {}] [device: {}] [NCCLSEE]%$ %v",
        hostname, device_id));

    // Load environment variable for log level
    logger::cfg::load_env_levels("NCCLSEE_LOG_LEVEL");

    return 0;
}();

} // namespace ncclsee
#include "cupti_helpers.hpp"

#include "logger.hpp"

namespace ncclsee::v4::cupti {

void init() {
    // TODO: Initialize CUPTI
    ncclsee::v4::logger::info("Initializing CUPTI");
}

void finalize() {
    // TODO: Finalize CUPTI
    ncclsee::v4::logger::info("Finalizing CUPTI");
}

} // namespace ncclsee::v4::cupti

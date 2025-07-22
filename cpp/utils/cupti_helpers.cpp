#include "cupti_helpers.hpp"

#include "logger.hpp"

namespace ncclsee::cupti {

void init() {
    // TODO: Initialize CUPTI
    ncclsee::logger::info("Initializing CUPTI");
}

void finalize() {
    // TODO: Finalize CUPTI
    ncclsee::logger::info("Finalizing CUPTI");
}

} // namespace ncclsee::cupti

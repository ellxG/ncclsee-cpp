#include "env_vars.hpp"

#include <cstdlib>

#include <iostream>
#include <string>

namespace ncclsee {

EnvVars env_vars = []() {
    EnvVars vars;
    const char *verbose_env = std::getenv("NCCLSEE_VERBOSE");
    if (verbose_env && std::string(verbose_env) != "0") {
        vars.verbose = true;
    }
    if (vars.verbose) {
        std::clog << "NCCLSEE Profiler environment variables:\n";
        std::clog << "  NCCLSEE_VERBOSE: " << (vars.verbose ? "true" : "false")
                  << '\n';
    }
    return vars;
}();

} // namespace ncclsee
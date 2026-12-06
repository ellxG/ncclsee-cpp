# NCCLsee (C++ version)

# Quick Start Guide
1. Clone the repository:
```bash
git clone https://github.com/ellxG/ncclsee-cpp.git
cd ncclsee-cpp
```
2. Initialize and update submodules (NCCL and spdlog):
```bash
git submodule update --init --recursive
```
3. Build the project:
```bash
cmake . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

# Usage
Run the NCCL application with the `NCCL_PROFILER_PLUGIN=/path/to/profiler.so` environment variable set. Example:
```bash
NCCLSEE_LOG_LEVEL=trace NCCLSEE_MODE=profiler NCCL_PROFILER_PLUGIN=~/NCCL/ncclsee-cpp/build/libnccl-profiler.so mpirun -N 2 ./your_nccl_application
```

The most important environment variables of `NCCLSEE` are:
- `NCCLSEE_MODE`: Profiling mode. `[profiler, tracer, full]` (default: `profiler`)
- `NCCLSEE_TRACING_VERBOSITY`: Tracer verbosity level. `[minimal, moderate, verbose]` (default: `moderate`)

- `NCCLSEE_OUTPUT_DIR`: Directory to save profiling results (default: current directory).
- `NCCLSEE_OUTPUT_FILE`: Output file name (default: `ncclsee_<hostname>_<device_id>.[json|csv]`).
- `NCCLSEE_LOG_LEVEL`: Runtime logging level. `[trace, debug, info, warn, err, critical]` (default: `err`) 
- `NCCL_PROFILE_EVENT_MASK`: Bitmask to select which NCCL events to profile (default: `ncclProfileColl | ncclProfileP2p | ncclProfileKernelCh`). Possible values:
```
enum {
  ncclProfileGroup     = (1 << 0),  // group event type
  ncclProfileColl      = (1 << 1),  // host collective call event type
  ncclProfileP2p       = (1 << 2),  // host point-to-point call event type
  ncclProfileProxyOp   = (1 << 3),  // proxy operation event type
  ncclProfileProxyStep = (1 << 4),  // proxy step event type
  ncclProfileProxyCtrl = (1 << 5),  // proxy control event type
  ncclProfileKernelCh  = (1 << 6),  // kernel channel event type
  ncclProfileNetPlugin = (1 << 7),  // network plugin-defined, events
};
```

# Internal logging
 Logging level can be chosen both at compile time and runtime. Runtime log level trumps compile time level cannot be higher than compile time level.
- `-DNCCLSEE_LOG_LEVEL`: Compile time logging level. `[TRACE, DEBUG, INFO, WARN, ERROR, CRITICAL, OFF]` (default: `WARN`)

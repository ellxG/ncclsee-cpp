# NCCLsee (C++ version)

# Quick Start Guide
1. Clone the repository:
```bash
git clone https://github.com/ruben-laso/ncclsee-cpp.git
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
Run the NCCL application with the NCCLSEE environment variable set. Example:
```bash
NCCLSEE_LOG_LEVEL=trace NCCL_PROFILER_PLUGIN=~/NCCL/ncclsee-cpp/build/libnccl-profiler.so mpirun -N 2 ./your_nccl_application
```

Note the use of `NCCLSEE_LOG_LEVEL` to set the logging level. Available levels are:
- `trace`
- `debug`
- `info`
- `warn`
- `err` (default)
- `critical`

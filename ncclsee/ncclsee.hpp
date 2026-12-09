#pragma once

#ifndef NCCL_PROFILER_VERSION
  #error "NCCL_PROFILER_VERSION must be defined by the build system"
#endif

//TODO: not required when using compile time versioning (?)
#if NCCL_PROFILER_VERSION == 8
  #include "ncclsee/v8/ncclsee-v8.hpp"
#elif NCCL_PROFILER_VERSION == 7
  #include "ncclsee/v7/ncclsee-v7.hpp"
#elif NCCL_PROFILER_VERSION == 6
  #include "ncclsee/v6/ncclsee-v6.hpp"
#elif NCCL_PROFILER_VERSION == 5
  #include "ncclsee/v5/ncclsee-v5.hpp"
#elif NCCL_PROFILER_VERSION == 4
  #include "ncclsee/v4/ncclsee-v4.hpp"
#else
  #error "Unsupported NCCL_PROFILER_VERSION"
#endif

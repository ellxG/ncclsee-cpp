#pragma once

#ifndef NCCL_PROFILER_VERSION
  #error "NCCL_PROFILER_VERSION must be defined by the build system"
#endif

#if NCCL_PROFILER_VERSION == 8
  #include "ncclsee/v8/ncclsee-v8.hpp"
#elif NCCL_PROFILER_VERSION == 7
  #include "ncclsee/v7/ncclsee-v7.hpp"
#else
  #error "Unsupported NCCL_PROFILER_VERSION"
#endif

#pragma once

#ifndef NCCL_PROFILER_VERSION
  #error "NCCL_PROFILER_VERSION must be defined by the build system"
#endif

#if NCCL_PROFILER_VERSION == 8
  #include "ncclsee/v7/output/profiler/profiler.hpp" // same profiler, just different timing
  #include "ncclsee/v7/output/tracer/tracer.hpp"
#elif NCCL_PROFILER_VERSION == 7
  #include "ncclsee/v7/output/profiler/profiler.hpp"
  #include "ncclsee/v7/output/tracer/tracer.hpp"
#else
#error "Unsupported NCCL_PROFILER_VERSION"
#endif

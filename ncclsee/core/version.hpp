#pragma once

#ifndef NCCL_PROFILER_VERSION
  #error "NCCL_PROFILER_VERSION must be defined by the build system"
#endif

#if NCCL_PROFILER_VERSION == 8
  #include "nccl/profiler_v8.h"
  #define NCCL_PROFILER_SYMBOL ncclProfiler_v8
  namespace ncclsee {
    namespace v8 {}  //declare
    namespace version = v8; //alias
  }
#elif NCCL_PROFILER_VERSION == 7
  #include "nccl/profiler_v7.h"
  namespace ncclsee {
    namespace v7 {}
    namespace version = v7;
  }
  #define NCCL_PROFILER_SYMBOL ncclProfiler_v7
#else
  #error "Unsupported NCCL_PROFILER_VERSION"
#endif

namespace ncclsee {

#if NCCL_PROFILER_VERSION == 8
  using Profiler_t = ncclProfiler_v8_t;
  using EventDescr_t = ncclProfilerEventDescr_v8_t;
  using EventStateArgs_t = ncclProfilerEventStateArgs_v8_t;
  using Config_t = ncclProfilerConfig_v8_t;
#elif NCCL_PROFILER_VERSION == 7
  using Profiler_t = ncclProfiler_v7_t;
  using EventDescr_t = ncclProfilerEventDescr_v7_t;
  using EventStateArgs_t = ncclProfilerEventStateArgs_v7_t;
#endif

} // namespace ncclsee
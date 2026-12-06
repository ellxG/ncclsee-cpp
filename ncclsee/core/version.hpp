#pragma once

#ifndef NCCL_PROFILER_VERSION
  #error "NCCL_PROFILER_VERSION must be defined by the build system"
#endif

#if NCCL_PROFILER_VERSION == 8
  #include "nccl/profiler_v8.h"
  #include "ncclsee/v8/stopwatch.hpp"

  #define NCCL_PROFILER_SYMBOL ncclProfiler_v8
  namespace ncclsee {
    namespace v7 {
      namespace profiler {}
      namespace tracer {}
    }
    namespace v8::watch {}

    namespace watch_version = v8::watch;
    namespace profiler_version = v7::profiler;
    namespace tracer_version = v7::tracer;
  }

#elif NCCL_PROFILER_VERSION == 7
  #include "nccl/profiler_v7.h"
  #include "ncclsee/v7/stopwatch.hpp"

  namespace ncclsee {
    namespace v7 {
      namespace profiler {}
      namespace tracer {}
      namespace watch {}
    }

    namespace watch_version = v7::watch;
    namespace profiler_version = v7::profiler;
    namespace tracer_version = v7::tracer;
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
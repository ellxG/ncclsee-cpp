#pragma once

#ifndef NCCL_PROFILER_VERSION
  #error "NCCL_PROFILER_VERSION must be defined by the build system"
#endif

#include "nccl/profiler.h"

// FIXME(API version decoupling): v4-v6 currently reuse v7_t descriptors internally so core
// compiles without version macros (v4-v6 adapters widen descriptors at entry).
// Option: Replace by decoupling EventBase/event_types from inheriting EventDescr_t.

#if NCCL_PROFILER_VERSION == 8
  #define NCCL_PROFILER_SYMBOL ncclProfiler_v8
#elif NCCL_PROFILER_VERSION <= 7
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
#elif NCCL_PROFILER_VERSION >= 4 && NCCL_PROFILER_VERSION <= 7
  using Profiler_t = ncclProfiler_v7_t;
  using EventDescr_t = ncclProfilerEventDescr_v7_t;
  using EventStateArgs_t = ncclProfilerEventStateArgs_v7_t;
#endif

/*
#if NCCL_PROFILER_VERSION == 8
  using Profiler_t = ncclProfiler_v8_t;
  using EventDescr_t = ncclProfilerEventDescr_v8_t;
  using EventStateArgs_t = ncclProfilerEventStateArgs_v8_t;
  using Config_t = ncclProfilerConfig_v8_t;
#elif NCCL_PROFILER_VERSION == 7
  using Profiler_t = ncclProfiler_v7_t;
  using EventDescr_t = ncclProfilerEventDescr_v7_t;
  using EventStateArgs_t = ncclProfilerEventStateArgs_v7_t;
#elif NCCL_PROFILER_VERSION == 6
  using Profiler_t = ncclProfiler_v6_t;
  using EventDescr_t = ncclProfilerEventDescr_v6_t;
  using EventStateArgs_t = ncclProfilerEventStateArgs_v6_t;
#elif NCCL_PROFILER_VERSION == 5
  using Profiler_t = ncclProfiler_v5_t;
  using EventDescr_t = ncclProfilerEventDescr_v5_t;
  using EventStateArgs_t = ncclProfilerEventStateArgs_v5_t;
#elif NCCL_PROFILER_VERSION == 4
  using Profiler_t = ncclProfiler_v4_t;
  using EventDescr_t = ncclProfilerEventDescr_v4_t;
  using EventStateArgs_t = ncclProfilerEventStateArgs_v4_t;
#endif
*/

} // namespace ncclsee
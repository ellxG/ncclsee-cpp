#pragma once

#ifndef NCCL_PROFILER_VERSION
  #error "NCCL_PROFILER_VERSION must be defined by the build system"
#endif

#include "nccl/profiler.h"

#if NCCL_PROFILER_VERSION == 8
  #define NCCL_PROFILER_SYMBOL ncclProfiler_v8
#elif NCCL_PROFILER_VERSION == 7
  #define NCCL_PROFILER_SYMBOL ncclProfiler_v7
#elif NCCL_PROFILER_VERSION == 6
  #define NCCL_PROFILER_SYMBOL ncclProfiler_v6
#elif NCCL_PROFILER_VERSION == 5
  #define NCCL_PROFILER_SYMBOL ncclProfiler_v5
#elif NCCL_PROFILER_VERSION == 4
  #define NCCL_PROFILER_SYMBOL ncclProfiler_v4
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

// TODO: Used for more robust versioning, see tracer/kernel_phase.cpp
template <typename T>
concept HasCeColl = requires(const T& d) { d.ceColl; };

template <typename T>
concept HasKernelPhase = requires(const T& d) { d.kernelPhase; };

template <typename T>
concept HasGroupApi = requires(const T& d) { d.groupApi; };

template <typename T>
concept HasCollApi = requires(const T& d) { d.collApi; };

template <typename T>
concept HasP2pApi = requires(const T& d) { d.p2pApi; };

} // namespace ncclsee
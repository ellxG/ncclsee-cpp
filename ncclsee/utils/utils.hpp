#pragma once

#include <sys/syscall.h>
#include <unistd.h>

#include <cstring>
#include <ctime>

#include <chrono>
#include <cstdlib>
#include <mutex>
#include <string>

#include <cuda_runtime.h>
#include <nccl/profiler.h>

#include "ncclsee/utils/types.hpp"

namespace ncclsee::utils {

inline auto hostname() {
  char hostname[1024];
  if (gethostname(hostname, sizeof(hostname)) != 0) {
    std::strncpy(hostname, "unknown", sizeof(hostname) - 1);
    hostname[sizeof(hostname) - 1] = '\0';
  }
  return std::string(hostname);
}

inline auto getpid() {
  return ::getpid();
}

inline auto gettid() {
#ifdef NCCLSEE_HAVE_GETTID
  return ::gettid();
#else
  return static_cast<pid_t>(syscall(SYS_gettid));
#endif
}

inline auto device_id() {
  int cuda_device_id = 0;
  if (cudaGetDevice(&cuda_device_id) != cudaSuccess) {
    return -1; // Return -1 if device ID cannot be retrieved
  }
  return cuda_device_id >= 0 ? cuda_device_id : -1;
}

inline auto device_id_str() {
  const auto id = device_id();
  return id >= 0 ? std::to_string(id) : "unknown";
}

inline auto comm_hash_to_str(const uint64_t comm_hash) {
  std::string hash_str(16, '0');
  std::snprintf(&hash_str[0], hash_str.size() + 1, "%016lx", comm_hash);
  return hash_str;
}

inline auto time_point_to_fmt(const time_point_system_t& time_point,
                              const char* format = "%Y-%m-%d %H:%M:%S") -> std::string {
  const auto point_time_t = clock_system_t::to_time_t(time_point);
  const std::tm* tm = std::localtime(&point_time_t);
  char time_buffer[64]; // Buffer for formatted time string
  std::strftime(time_buffer, sizeof(time_buffer), format, tm);
  return {time_buffer};
}

template <typename DurationType = std::chrono::nanoseconds>
auto since_epoch(const time_point_system_t& time_point) -> uint64_t {
  const auto duration = time_point.time_since_epoch();
  return std::chrono::duration_cast<DurationType>(duration).count();
}

inline auto ns_since_epoch(const time_point_system_t& time_point) -> uint64_t {
  return since_epoch<std::chrono::nanoseconds>(time_point);
}

inline auto us_since_epoch(const time_point_system_t& time_point) -> uint64_t {
  return since_epoch<std::chrono::microseconds>(time_point);
}

inline auto ptimer_to_secs(const uint64_t& time) -> double {
  // 1 tick = 1 ns
  return static_cast<double>(time) / 1e9; // Convert to seconds
}

inline uint64_t measure_time_ns() noexcept {
  return static_cast<uint64_t>(
    std::chrono::duration_cast<std::chrono::nanoseconds>(
    time_point_t::clock::now().time_since_epoch()
    ).count());
}

inline void init_event_activation_mask(int* eActivationMask, int defaultMask) {
  // static const also an option (?)
  static std::once_flag init_flag;
  std::call_once(init_flag, [&]() {
    const char* str = std::getenv("NCCL_PROFILE_EVENT_MASK");
    __atomic_store_n(eActivationMask, str ? std::atoi(str) : defaultMask, __ATOMIC_RELAXED);
  });

  const int mask = __atomic_load_n(eActivationMask, __ATOMIC_RELAXED);

  NCCLSEE_LOG_INFO("Event activation mask set to {}", mask);

  NCCLSEE_LOG_DEBUG("Group profiling is enabled: {}",
                    (mask & ncclProfileGroup) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Collective profiling is enabled: {}",
                    (mask & ncclProfileColl) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("P2P profiling is enabled: {}",
                    (mask & ncclProfileP2p) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Proxy operation profiling is enabled: {}",
                    (mask & ncclProfileProxyOp) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Proxy step profiling is enabled: {}",
                    (mask & ncclProfileProxyStep) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Proxy control profiling is enabled: {}",
                    (mask & ncclProfileProxyCtrl) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Kernel channel profiling is enabled: {}",
                    (mask & ncclProfileKernelCh) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("NetPlugin profiling is enabled: {}",
                    (mask & ncclProfileNetPlugin) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Group API profiling is enabled: {}",
                    (mask & ncclProfileGroupApi) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Collective API profiling is enabled: {}",
                    (mask & ncclProfileCollApi) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("P2P API profiling is enabled: {}",
                    (mask & ncclProfileP2pApi) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Kernel launch profiling is enabled: {}",
                    (mask & ncclProfileKernelLaunch) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Copy Engine Collective profiling is enabled: {}",
                    (mask & ncclProfileCeColl) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Copy Engine Sync profiling is enabled: {}",
                    (mask & ncclProfileCeSync) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Copy Engine Batch profiling is enabled: {}",
                    (mask & ncclProfileCeBatch) ? "yes" : "no");
  NCCLSEE_LOG_DEBUG("Kernel phase profiling is enabled: {}",
                    (mask & ncclProfileKernelPhase) ? "yes" : "no");
}

} // namespace ncclsee::utils
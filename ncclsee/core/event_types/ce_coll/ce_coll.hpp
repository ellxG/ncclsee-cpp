#pragma once

#include "ncclsee/core/event_types/event_base.hpp"

#include <cuda_runtime.h>
#include <driver_types.h>
#include <functional>

namespace ncclsee::core {

struct CeCollective final : EventBase {
  cudaStream_t stream;
  cudaEvent_t start_event;
  cudaEvent_t stop_event;

  mutable uint64_t gpu_duration_ns; //TODO: mutable to allow is_complete() const override


  //FIXME: If the buffer is large, a very high number of events have to stored
  //until the buffer is flushed
  CeCollective(const EventDescr_t& descr, id_t event_id,
    [[maybe_unused]] std::atomic<id_t>& global_id_ref, uint64_t start_time)
    : EventBase(descr, event_id, global_id_ref, start_time),
          stream(nullptr),
          start_event(nullptr),
          stop_event(nullptr),
          gpu_duration_ns(0) {
    std::invoke([&]<typename T>(const T& d) {
      if constexpr (HasCeColl<T>) {
        stream = static_cast<cudaStream_t>(d.ceColl.stream);

        cudaStreamCaptureStatus pCaptureStatus = cudaStreamCaptureStatusNone;
        cudaStreamIsCapturing(stream, &pCaptureStatus);

        // during graph capture no events are put onto the stream
        if (pCaptureStatus == cudaStreamCaptureStatusNone) {
          cudaEventCreate(&start_event);
          cudaEventCreate(&stop_event);

          cudaEventRecord(start_event, stream); // put the starting event onto the stream
        }
      }
    }, descr);
  }

  ~CeCollective() override {
    if (start_event) {
      cudaEventDestroy(start_event);
    }
    if (stop_event) {
      cudaEventDestroy(stop_event);
    }
  }

  CeCollective(const CeCollective&) = delete;
  CeCollective& operator=(const CeCollective&) = delete;

  void enqueue_stop_event() const {
    if (stop_event) {
      cudaEventRecord(stop_event, stream); // put the ending event onto the stream
      // now the executing kernels are sandwiched between the two events
    }

  }

  void measure_gpu_exec_time() const {
    if (start_event && stop_event) {
      float tmp{0};
      cudaEventElapsedTime(&tmp, start_event, stop_event);
      gpu_duration_ns = static_cast<uint64_t>(static_cast<double>(tmp) * 1e6);
    }
  }

  [[nodiscard]] bool is_complete() const override {
    // TODO: stopped is set before stop_event is recorded
    if (!stopped) {
      return false;
    }
    if (stop_event) {
      cudaError_t status = cudaEventQuery(stop_event);
      if (status == cudaSuccess) {
        measure_gpu_exec_time();
        return true;
      }
      if (status == cudaErrorNotReady) {
        return false;
      }
    }
    NCCLSEE_LOG_WARN("CE Collective capture failed. Event ID: {}", event_id);
    return true;
  }

  [[nodiscard]] uint64_t effective_stop() const override {
    return start_time + gpu_duration_ns;
  }

  [[nodiscard]] uint64_t runtime() const override {
    return gpu_duration_ns;
  }
};

} // ncclsee::core

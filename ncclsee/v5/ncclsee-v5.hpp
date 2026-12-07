#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

namespace ncclsee::v5 {
static auto plugin_name = "NCCLSEE-Profiler-v5";

ncclResult_t init(void** context, uint64_t commId, int* eActivationMask, const char* commName,
                  int nNodes, int nranks, int rank, ncclDebugLogger_t logfn);

ncclResult_t event_start(void* context, void** eHandle, ncclProfilerEventDescr_v5_t* eDescr);

ncclResult_t event_stop(void* eHandle);

ncclResult_t event_record(void* eHandle, ncclProfilerEventState_v5_t eState,
                          ncclProfilerEventStateArgs_v5_t* eStateArgs);

ncclResult_t finalize(void* context);

} // namespace ncclsee::v5

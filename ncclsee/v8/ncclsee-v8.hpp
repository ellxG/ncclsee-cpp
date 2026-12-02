#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

namespace ncclsee::v8 {
static auto plugin_name = "NCCLSEE-Profiler-v8";

ncclResult_t init(void** context, uint64_t commId, int* eActivationMask, const char* commName,
                  int nNodes, int nranks, int rank, ncclDebugLogger_t logfn,
                  ncclProfilerConfig_v8_t* config);

ncclResult_t event_start(void* context, void** eHandle, ncclProfilerEventDescr_v8_t* eDescr);

ncclResult_t event_stop(void* eHandle, ncclProfilerEventDescr_v8_t* eDescr);

ncclResult_t event_record(void* eHandle, ncclProfilerEventState_v8_t eState,
                          ncclProfilerEventStateArgs_v8_t* eStateArgs);

ncclResult_t finalize(void* context);

} // namespace ncclsee::v8

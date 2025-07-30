#pragma once

// Profiler interface from NCCL
#include <nccl/profiler.h>

namespace ncclsee::v4 {
static const char* plugin_name = "NCCLSEE-Profiler-v4";

ncclResult_t init(void **context, int *eActivationMask, const char *commName,
                  uint64_t commHash, int nNodes, int nranks, int rank,
                  ncclDebugLogger_t logfn);

ncclResult_t finalize(void *context);


ncclResult_t event_start(void *context, void **eHandle,
                         ncclProfilerEventDescr_v4_t *eDescr);

ncclResult_t event_stop(void *eHandle);

ncclResult_t event_record(void *eHandle, ncclProfilerEventState_v4_t eState,
                          ncclProfilerEventStateArgs_v4_t *eStateArgs);

} // namespace ncclsee::v4

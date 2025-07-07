// NCCLSEE includes
#include "ncclsee.hpp"

ncclProfiler_v2_t ncclProfiler_v2 = {.name = ncclsee::plugin_name,
                                     .init = ncclsee::init,
                                     .startEvent = ncclsee::event_start,
                                     .stopEvent = ncclsee::event_stop,
                                     .recordEventState = ncclsee::event_record,
                                     .finalize = ncclsee::finalize};
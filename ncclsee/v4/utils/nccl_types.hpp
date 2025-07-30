#pragma once

#include <nccl/types.h>

#include <cstring>

namespace ncclsee::v4 {

inline int ncclTypeSize(ncclDataType_t type) {
    switch (type) {
    case ncclInt8:
    case ncclUint8:
#ifdef ncclFloat8e4m3
    case ncclFloat8e4m3:
#endif
#ifdef ncclFloat8e5m2
    case ncclFloat8e5m2:
#endif
        return 1;
    case ncclFloat16:
    case ncclBfloat16:
        return 2;
    case ncclInt32:
    case ncclUint32:
    case ncclFloat32:
        return 4;
    case ncclInt64:
    case ncclUint64:
    case ncclFloat64:
        return 8;
    default:
        return -1;
    }
}

const char *ncclDatatypeToString(ncclDataType_t type) {
    switch (type) {
    case ncclInt8:
        return "ncclInt8";
    case ncclInt32:
        return "ncclInt32";
    case ncclUint32:
        return "ncclUint32";
    case ncclInt64:
        return "ncclInt64";
    case ncclUint64:
        return "ncclUint64";
    case ncclFloat16:
        return "ncclFloat16";
    case ncclFloat32:
        return "ncclFloat32";
    case ncclFloat64:
        return "ncclFloat64";
    case ncclBfloat16:
        return "ncclBfloat16";
#ifdef ncclFloat8e4m3
    case ncclFloat8e4m3:
        return "ncclFloat8e4m3";
#endif
#ifdef ncclFloat8e5m2
    case ncclFloat8e5m2:
        return "ncclFloat8e5m2";
#endif
    default:
        return "Unknown";
    }
}

const ncclDataType_t ncclTypeFromString(const char *nccl_type) {
    if (strcmp(nccl_type, "ncclInt8") == 0) {
        return ncclInt8;
    } else if (strcmp(nccl_type, "ncclUint8") == 0) {
        return ncclUint8;
    }
#ifdef ncclFloat8e4m3
    else if (strcmp(nccl_type, "ncclFloat8e4m3") == 0) {
        return ncclFloat8e4m3;
    }
#endif
#ifdef ncclFloat8e5m2
    else if (strcmp(nccl_type, "ncclFloat8e5m2") == 0) {
        return ncclFloat8e5m2;
    }
#endif
    else if (strcmp(nccl_type, "ncclFloat16") == 0) {
        return ncclFloat16;
    } else if (strcmp(nccl_type, "ncclBfloat16") == 0) {
        return ncclBfloat16;
    } else if (strcmp(nccl_type, "ncclInt32") == 0) {
        return ncclInt32;
    } else if (strcmp(nccl_type, "ncclUint32") == 0) {
        return ncclUint32;
    } else if (strcmp(nccl_type, "ncclFloat32") == 0) {
        return ncclFloat32;
    } else if (strcmp(nccl_type, "ncclInt64") == 0) {
        return ncclInt64;
    } else if (strcmp(nccl_type, "ncclUint64") == 0) {
        return ncclUint64;
    } else if (strcmp(nccl_type, "ncclFloat64") == 0) {
        return ncclFloat64;
    }
    // If no match found, return an invalid type
    return static_cast<ncclDataType_t>(-1);
}

const int ncclTypeSize(const char *nccl_type) {
    if (nccl_type == NULL) {
        // Error: datatype is NULL print error message
        fprintf(stderr,
                "ncclsee Error: NULL datatype passed to getNCCLTypeSize\n");
        // Return -1 to indicate error, the caller should check for this
        return -1;
    }

    ncclDataType_t type = ncclTypeFromString(nccl_type);

    return ncclTypeSize(type);
}

} // namespace ncclsee::v4
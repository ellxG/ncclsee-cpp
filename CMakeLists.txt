cmake_minimum_required(VERSION 3.15)
project(ncclsee LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# API version
set(NCCL_PROFILER_VERSION "7" CACHE STRING "NCCL profiler API version")
if("${NCCL_PROFILER_VERSION}" STREQUAL "")
    set(NCCL_PROFILER_VERSION "7")
endif()

add_library(ncclsee SHARED
        ncclsee/ncclsee.cpp
        ncclsee/core/output/output.cpp
        ncclsee/core/output/profiler/profiler.cpp
        ncclsee/core/output/tracer/tracer.cpp
        ncclsee/core/output/tracer/events/collApi.cpp
        ncclsee/core/output/tracer/events/collective.cpp
        ncclsee/core/output/tracer/events/group.cpp
        ncclsee/core/output/tracer/events/groupApi.cpp
        ncclsee/core/output/tracer/events/kernelCh.cpp
        ncclsee/core/output/tracer/events/kernelLaunch.cpp
        ncclsee/core/output/tracer/events/kernelPhase.cpp
        ncclsee/core/output/tracer/events/p2p.cpp
        ncclsee/core/output/tracer/events/p2pApi.cpp
        ncclsee/core/output/tracer/events/proxyCtrl.cpp
        ncclsee/core/output/tracer/events/proxyOp.cpp
        ncclsee/core/output/tracer/events/proxyStep.cpp
        ncclsee/utils/logger.cpp
        ncclsee/core/version.hpp
        ncclsee/core/output/printer.cpp
        ncclsee/core/event_types/event_base.cpp
        ncclsee/core/event_types/collective/collective.cpp
        ncclsee/core/event_types/coll_api/coll_api.hpp
        ncclsee/core/event_types/coll_api/coll_api_start.hpp
        ncclsee/core/event_types/coll_api/coll_api_stop.hpp
        ncclsee/core/event_types/group_api/group_api.hpp
        ncclsee/core/event_types/group_api/group_api_start.hpp
        ncclsee/core/event_types/group_api/group_api_stop.hpp
        ncclsee/core/event_types/kernel_launch/kernel_launch.hpp
        ncclsee/core/event_types/kernel_launch/kernel_launch_start.hpp
        ncclsee/core/event_types/kernel_launch/kernel_launch_stop.hpp
        ncclsee/core/event_types/p2p_api/p2p_api.hpp
        ncclsee/core/event_types/p2p_api/p2p_api_start.hpp
        ncclsee/core/event_types/p2p_api/p2p_api_stop.hpp
        ncclsee/core/output/tracer/events/ceColl.cpp
)

if(NCCL_PROFILER_VERSION STREQUAL "4")
    target_sources(ncclsee PRIVATE
            ncclsee/v4/ncclsee-v4.cpp
    )
elseif(NCCL_PROFILER_VERSION STREQUAL "5")
    target_sources(ncclsee PRIVATE
            ncclsee/v5/ncclsee-v5.cpp
    )
elseif(NCCL_PROFILER_VERSION STREQUAL "6")
    target_sources(ncclsee PRIVATE
            ncclsee/v6/ncclsee-v6.cpp
    )
elseif(NCCL_PROFILER_VERSION STREQUAL "7")
    target_sources(ncclsee PRIVATE
            ncclsee/v7/ncclsee-v7.cpp
    )
elseif(NCCL_PROFILER_VERSION STREQUAL "8")
    target_sources(ncclsee PRIVATE
            ncclsee/v8/ncclsee-v8.cpp
    )
else()
    message(FATAL_ERROR "Unsupported NCCL_PROFILER_VERSION: '${NCCL_PROFILER_VERSION}'. Expected 4, 5, 6, 7, or 8.")
endif()

target_compile_definitions(ncclsee PUBLIC "NCCL_PROFILER_VERSION=${NCCL_PROFILER_VERSION}")

include(CheckFunctionExists)
check_function_exists(gettid NCCLSEE_HAVE_GETTID)
if(NCCLSEE_HAVE_GETTID)
    target_compile_definitions(ncclsee PRIVATE NCCLSEE_HAVE_GETTID=1)
endif()

target_include_directories(ncclsee
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/"
)

target_include_directories(ncclsee
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/cpp"
)

# log level
set(NCCLSEE_LOG_LEVEL "WARN" CACHE STRING
        "Compile-time log level (TRACE, DEBUG, INFO, WARN, ERROR, CRITICAL, OFF)")
set_property(CACHE NCCLSEE_LOG_LEVEL PROPERTY STRINGS
        TRACE DEBUG INFO WARN ERROR CRITICAL OFF)

string(TOUPPER "${NCCLSEE_LOG_LEVEL}" _ncclsee_log_level)
set(_ncclsee_valid_levels TRACE DEBUG INFO WARN ERROR CRITICAL OFF)
if(NOT _ncclsee_log_level IN_LIST _ncclsee_valid_levels)
    message(FATAL_ERROR
            "Invalid NCCLSEE_LOG_LEVEL='${NCCLSEE_LOG_LEVEL}'. "
            "Valid values: ${_ncclsee_valid_levels}")
endif()

target_compile_definitions(ncclsee PRIVATE
        NCCLSEE_ACTIVE_LOG_LEVEL=NCCLSEE_LOG_LEVEL_${_ncclsee_log_level}
)

# Unconditional external dependencies
target_include_directories(ncclsee
        SYSTEM
        PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/ext-libs/json/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/ext-libs/range-v3/include"
)

# Conditional spdlog include (only when logging is not OFF)
if(NOT _ncclsee_log_level STREQUAL "OFF")
    target_include_directories(ncclsee
            SYSTEM
            PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/ext-libs/spdlog/include"
    )
endif()

# Find CUDA toolkit (required for CUDA::cudart target)
find_package(CUDAToolkit REQUIRED)

# Link CUDA headers and libraries
target_link_libraries(ncclsee
    PRIVATE
    CUDA::cudart
)

# Ensure output directory variable is set
set(LIB_OUTPUT_DIR ${CMAKE_LIBRARY_OUTPUT_DIRECTORY})
if(NOT LIB_OUTPUT_DIR)
    set(LIB_OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR})
endif()

add_custom_command(TARGET ncclsee POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E create_symlink
    $<TARGET_FILE:ncclsee>
    ${LIB_OUTPUT_DIR}/libnccl-profiler.so
    COMMENT "Creating symlink libnccl-profiler.so -> libncclsee.so"
)

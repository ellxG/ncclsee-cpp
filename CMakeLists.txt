cmake_minimum_required(VERSION 3.15)
project(ncclsee LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ncclsee SHARED
        ncclsee/ncclsee.cpp
        ncclsee/v7/ncclsee-v7.cpp
        ncclsee/core/output/output.cpp
        ncclsee/core/output/profiler/profiler.cpp
        ncclsee/core/output/tracer/tracer.cpp
        ncclsee/core/output/tracer/events/collective.cpp
        ncclsee/core/output/tracer/events/group.cpp
        ncclsee/core/output/tracer/events/kernelCh.cpp
        ncclsee/v7/output/tracer/events/kernelPhase.cpp
        ncclsee/core/output/tracer/events/p2p.cpp
        ncclsee/core/output/tracer/events/proxyCtrl.cpp
        ncclsee/core/output/tracer/events/proxyOp.cpp
        ncclsee/core/output/tracer/events/proxyStep.cpp
        ncclsee/utils/logger.cpp
        ncclsee/core/version.hpp
        ncclsee/v7/output/profiler/profiler.hpp
        ncclsee/v7/output/profiler/profiler.cpp
        ncclsee/core/output/printer.cpp
        ncclsee/core/output/printer_version.hpp
        ncclsee/core/stopwatch.hpp
        ncclsee/core/event_types/collective/collective.hpp
        ncclsee/core/event_types/collective/collective.cpp
        ncclsee/core/event_types/collective/collective_start.hpp
        ncclsee/core/event_types/base/event_base.hpp
        ncclsee/core/event_types/base/event_base.cpp
        ncclsee/core/event_types/collective/collective_stop.hpp
        ncclsee/core/event_types/group/group.hpp
        ncclsee/core/event_types/group/group_start.hpp
        ncclsee/core/event_types/group/group_stop.hpp
        ncclsee/core/event_types/kernel_ch/kernel_ch.hpp
        ncclsee/core/event_types/kernel_ch/kernel_ch_start.hpp
        ncclsee/core/event_types/kernel_ch/kernel_ch_stop.hpp
        ncclsee/v7/event_types/kernel_phase/kernel_phase.hpp
        ncclsee/v7/event_types/kernel_phase/kernel_phase_start.hpp
        ncclsee/v7/event_types/kernel_phase/kernel_phase_stop.hpp
        ncclsee/core/event_types/p2p/p2p.hpp
        ncclsee/core/event_types/p2p/p2p_start.hpp
        ncclsee/core/event_types/p2p/p2p_stop.hpp
        ncclsee/v7/event_types/kernel_phase/kernel_phase_record.hpp
        ncclsee/core/event_types/kernel_ch/kernel_ch_record.hpp
        ncclsee/core/event_types/event_registry.hpp
        ncclsee/core/event_types/event_factory.hpp
        ncclsee/core/event_types/proxy/proxy_start.hpp
        ncclsee/core/event_types/proxy/proxy_op.hpp
        ncclsee/core/event_types/proxy/proxy_ctrl.hpp
        ncclsee/core/event_types/proxy/proxy_step.hpp
        ncclsee/core/event_types/proxy/proxy_record.hpp
        ncclsee/core/event_types/proxy/proxy_stop.hpp
        ncclsee/core/event_types/ce_coll/ce_coll.hpp
        ncclsee/core/event_types/ce_coll/ce_coll_start.hpp
        ncclsee/core/event_types/ce_coll/ce_coll_stop.hpp
        ncclsee/core/event_types/ce_coll/ce_coll.cpp
        ncclsee/v7/context.hpp
        ncclsee/v7/output/tracer/tracer.hpp
        ncclsee/v7/output/tracer/tracer.cpp
)

set(NCCL_PROFILER_VERSION "7" CACHE STRING "NCCL profiler API version")
if("${NCCL_PROFILER_VERSION}" STREQUAL "")
    set(NCCL_PROFILER_VERSION "7")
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

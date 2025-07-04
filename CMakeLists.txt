cmake_minimum_required(VERSION 3.20)
project(ncclsee)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ncclsee SHARED
    cpp/ncclsee.cpp
    cpp/env-vars.cpp
)

set(NCCL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/ext-libs/nccl/" CACHE PATH "Path to NCCL directory")
if(NOT EXISTS "${NCCL_DIR}/ext-profiler/example")
    message(FATAL_ERROR "NCCL directory does not contain 'ext-profiler/example'. Please check the NCCL_DIR path.")
endif()
target_include_directories(ncclsee
    PUBLIC
    "${NCCL_DIR}/ext-profiler/example"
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

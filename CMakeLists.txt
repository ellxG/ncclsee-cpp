cmake_minimum_required(VERSION 3.20)
project(ncclsee LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ncclsee SHARED
    cpp/ncclsee.cpp
    cpp/utils/env_vars.cpp
    cpp/utils/cupti_helpers.cpp
    cpp/utils/buffer_pool.c
)

target_include_directories(ncclsee
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/"
)

target_include_directories(ncclsee
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/cpp"
)

# Add dependencies for SPDLOG
target_include_directories(ncclsee
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/ext-libs/spdlog/include"
)

# Find CUDA toolkit (required for CUDA::cudart target)
find_package(CUDAToolkit REQUIRED)

# Link CUDA headers and libraries
target_include_directories(ncclsee
    PRIVATE
    ${CUDAToolkit_INCLUDE_DIRS}
)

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

cmake_minimum_required(VERSION 3.15)
project(ncclsee LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)


# If -DCMAKE_CUDA_ARCHITECTURES is not set, use the default architecture
if(NOT DEFINED CMAKE_CUDA_ARCHITECTURES)
    set(CMAKE_CUDA_ARCHITECTURES "70;75;80;86;89;90")
endif()

set_source_files_properties(
    ncclsee/utils/clock_gpu.cu
    PROPERTIES
        LANGUAGE CUDA
        CUDA_STANDARD 17
)

add_library(ncclsee SHARED
    ncclsee/ncclsee.cpp
    ncclsee/v4/ncclsee-v4.cpp
    ncclsee/v4/events/event.cpp
    ncclsee/v4/output/output.cpp
    ncclsee/v4/output/tracer/tracer.cpp
    ncclsee/v4/output/tracer/events/collective.cpp
    ncclsee/v4/output/tracer/events/group.cpp
    ncclsee/v4/output/tracer/events/kernelCh.cpp
    ncclsee/v4/output/tracer/events/p2p.cpp
    ncclsee/v4/output/tracer/events/proxyCtrl.cpp
    ncclsee/v4/output/tracer/events/proxyOp.cpp
    ncclsee/v4/output/tracer/events/proxyStep.cpp
    ncclsee/utils/logger.cpp
    ncclsee/utils/clock_gpu.cu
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
    SYSTEM
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/ext-libs/spdlog/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/ext-libs/json/include"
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

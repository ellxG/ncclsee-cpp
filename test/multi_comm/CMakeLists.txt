cmake_minimum_required(VERSION 3.12)
project(multi_comm)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

find_package(MPI REQUIRED)
find_package(CUDAToolkit REQUIRED)
find_package(NCCL REQUIRED)

add_executable(multi_comm multi_comm.cpp)

target_link_libraries(multi_comm MPI::MPI_CXX CUDA::cudart NCCL::NCCL)
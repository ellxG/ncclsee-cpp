#include "ncclsee/utils/clock_gpu.hpp"

#include <cuda_runtime.h>

#include <memory>
#include <stdexcept>

#define CUDA_CHECK(call)                                                       \
    do {                                                                       \
        cudaError_t err = call;                                                \
        if (err != cudaSuccess) {                                              \
            throw std::runtime_error("CUDA error in " __FILE__ ":" +           \
                                     std::to_string(__LINE__) + ": " +         \
                                     cudaGetErrorString(err));                 \
        }                                                                      \
    } while (0)

namespace ncclsee::utils {
__global__ void gpu_now_k(long long int *utime) {
    long long int start = 0;
    asm volatile("mov.u64 %0, %%globaltimer;" : "=l"(start));
    *utime = start;
}

auto gpu_now() -> long long int {
    long long int gpu_ref;

    static const auto gpu_ref_dev = []() {
        long long int *ptr = nullptr;
        CUDA_CHECK(cudaMalloc(&ptr, sizeof(long long int)));

        return std::unique_ptr<long long int, void (*)(long long int *)>(
            ptr, [](auto *p) { CUDA_CHECK(cudaFree(p)); });
    }();

    gpu_now_k<<<1, 1>>>(gpu_ref_dev.get());
    CUDA_CHECK(cudaDeviceSynchronize());

    CUDA_CHECK(cudaMemcpy(&gpu_ref, gpu_ref_dev.get(), sizeof(long long int),
                          cudaMemcpyDeviceToHost));

    return gpu_ref;
}
} // namespace ncclsee::utils
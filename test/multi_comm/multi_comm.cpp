#include <cstdio>
#include <cstdlib>
#include <cuda_runtime.h>
#include <mpi.h>
#include <nccl.h>

#define CHECK_CUDA(call)                                                       \
    do {                                                                       \
        cudaError_t e = (call);                                                \
        if (e != cudaSuccess) {                                                \
            fprintf(stderr, "CUDA error %s:%d: %s\n", __FILE__, __LINE__,      \
                    cudaGetErrorString(e));                                    \
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);                           \
        }                                                                      \
    } while (0)

#define CHECK_NCCL(call)                                                       \
    do {                                                                       \
        ncclResult_t r = (call);                                               \
        if (r != ncclSuccess) {                                                \
            fprintf(stderr, "NCCL error %s:%d: %s\n", __FILE__, __LINE__,      \
                    ncclGetErrorString(r));                                    \
            MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);                           \
        }                                                                      \
    } while (0)

auto create_NCCL_communicator() {
    int world_size, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    ncclUniqueId uid;
    if (rank == 0) {
        CHECK_NCCL(ncclGetUniqueId(&uid));
    }
    MPI_Bcast(&uid, sizeof(uid), MPI_BYTE, 0, MPI_COMM_WORLD);

    ncclComm_t comm;
    CHECK_NCCL(ncclCommInitRank(&comm, world_size, uid, rank));
    return comm;
}

template <int CommID> void comm_work(ncclComm_t comm);

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int world_size, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Get number of GPUs
    int n_gpus;
    CHECK_CUDA(cudaGetDeviceCount(&n_gpus));

    // Select GPU based on rank
    CHECK_CUDA(cudaSetDevice(rank % n_gpus));

    // Initialise communicators
    ncclComm_t comm1 = create_NCCL_communicator();
    // Collective on comm1
    comm_work<1>(comm1);

    // Create a second communicator
    ncclComm_t comm2 = create_NCCL_communicator();
    // Collective on comm2
    comm_work<2>(comm2);
    // Destroy comm2
    CHECK_NCCL(ncclCommDestroy(comm2));

    // Create a third communicator
    ncclComm_t comm3 = create_NCCL_communicator();
    // Collective on comm3
    comm_work<3>(comm3);

    // Destroy comm1 and comm3
    CHECK_NCCL(ncclCommDestroy(comm1));
    CHECK_NCCL(ncclCommDestroy(comm3));

    MPI_Finalize();
    return 0;
}

template <int CommID> void comm_work(ncclComm_t comm) {
    static constexpr int SIZE = CommID * 1024;
    static constexpr int NITERS = CommID * 1;
    printf("CommID=%d size=%d\n", CommID, SIZE);

    // Alloc buffers
    float *sendbuf;
    float *recvbuf;
    CHECK_CUDA(cudaMalloc(&sendbuf, SIZE * sizeof(float)));
    CHECK_CUDA(cudaMalloc(&recvbuf, SIZE * sizeof(float)));
    float hval = 1.0f;
    CHECK_CUDA(
        cudaMemcpy(sendbuf, &hval, sizeof(float), cudaMemcpyHostToDevice));
    CHECK_CUDA(cudaMemset(recvbuf, 0, SIZE * sizeof(float)));

    cudaStream_t stream;
    CHECK_CUDA(cudaStreamCreate(&stream));
    for (int i = 0; i < NITERS; i++) {
        CHECK_NCCL(ncclAllReduce(sendbuf, recvbuf, SIZE, ncclFloat, ncclSum,
                                 comm, stream));
        CHECK_CUDA(cudaStreamSynchronize(stream));
    }

    float out1[SIZE];
    CHECK_CUDA(cudaMemcpy(&out1, recvbuf, SIZE * sizeof(float),
                          cudaMemcpyDeviceToHost));

    printf("Comm%d allreduce result[0] = %f\n", CommID, out1[0]);

    cudaFree(sendbuf);
    cudaFree(recvbuf);
    cudaStreamDestroy(stream);
}

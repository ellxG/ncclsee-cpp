# NCCLSEE

This document contains some information about the assumptions of NCCLSEE, its design, and interesting facts about NCCL itself.

## NCCLSEE

- The profiling interface V4 for NCCL is based on a hierarchical model as shown below:
```
Group event
   |
   +- Collective event
   |  |
   |  +- ProxyOp event
   |  |  |
   |  |  +- ProxyStep event
   |  |     |
   |  |     +- NetPlugin event
   |  |
   |  +- KernelCh event
   |
   +- Point-to-point event
      |
      +- ProxyOp event
      |  |
      |  +- ProxyStep event
      |     |
      |     +- NetPlugin event
      |
      +- KernelCh event

ProxyCtrl event
```

To measure the time of each event, NCCLSEE relies on the timestamps collected from the CPU for each event.

The KernelCh events include the `pTimer` timestamps collected from the GPU kernel.
An equivalent CUDA kernel would be:
```cpp
__global__ void gpu_now_k(long long int *utime) {
    long long int start = 0;
    asm volatile("mov.u64 %0, %%globaltimer;" : "=l"(start));
    *utime = start;
}
```
These `pTimer` timestamps denote the start and end of the actual kernel execution on the GPU.
However, the clock of the GPU is not synchronized with the CPU clock, and synchronising them is non-trivial.

Therefore, NCCLSEE considers that the execution time of a communication operation is the time to launch the kernels (time between the start of the Group event to the end of the Collective event) plus the time between the earliest start and latest end of the children KernelCh events.

$$
T_{launch} = T_{Collective.end} - T_{Group.start}
T_{kernels} = max(T_{KernelCh.end}) - min(T_{KernelCh.start})
T_{comm} = T_{launch} + T_{kernels}
$$


## NCCL

- NCCL allows to show a list of collectives operations executed when exporting
```
NCCL_DEBUG=INFO
NCCL_DEBUG_SUBSYS=COLL
```
However, we observed some discrepancies between the collectives shown in the logs and the info obtained from the profiling interface.
These discrepancies are due to the fact that some operations with larger types (e.g., `ncclFloat32` or `ncclInt32`) are implemented using smaller types (e.g., `ncclInt8`).
For example, an `ncclAllGather` with $n$ `ncclFloat32` is implemented using $4n$ `ncclInt8`.

Therefore, whereas the logs would show:
```
lrdn3425:1562382:1562382 [0] NCCL INFO AllGather: opCount 0 sendbuff 0x14b84dfa9400 recvbuff 0x14b84dfa9e00 count 1 datatype 4 op 0 root 0 comm 0x428f56f0 [nranks=4] stream 0x3f68cf70
lrdn3425:1562382:1562520 [0] NCCL INFO AllReduce: opCount 768 sendbuff 0x14b7f2000000 recvbuff 0x14b7f2000000 count 791040 datatype 7 op 0 root 0 comm 0x428f56f0 [nranks=4] stream 0x3f68cf70
```
Where datatypes `4` and `7` correspond to `ncclInt64` and `ncclFloat32`.
Our profiler shows:
```
CommRanks,CommNodes,CommHash,CommName,Operation,Count,Datatype,#Calls,Seconds
4,1,eabeb8d830c3a31c,unnamed,AllGather,8,ncclInt8,1,0.355875
4,1,eabeb8d830c3a31c,unnamed,Broadcast,3072,ncclInt8,1,0.000017
```
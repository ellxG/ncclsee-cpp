#pragma once

#include <array>
#include <map>

// #include <nccl/collectives.h>

namespace ncclsee {
enum NCCL_Collectives {
    AllReduce,
    Broadcast,
    ReduceScatter,
    Reduce,
    AllGather,
    AllToAll,
    UnknownCollective,
    NUM_COLLECTIVES
};

static constexpr std::array<const char *, NUM_COLLECTIVES> nccl_coll_names = {
    "AllReduce", "Broadcast", "ReduceScatter",     "Reduce",
    "AllGather", "AllToAll",  "Unknown_Collective"};

static const std::map<NCCL_Collectives, const char *>
    nccl_coll_map = {
        {AllReduce, "AllReduce"},
        {Broadcast, "Broadcast"},
        {ReduceScatter, "ReduceScatter"},
        {Reduce, "Reduce"},
        {AllGather, "AllGather"},
        {AllToAll, "AllToAll"},
        {UnknownCollective, "Unknown_Collective"}};

static const std::map<const char *, NCCL_Collectives>
    nccl_coll_map_reverse = {
        {"AllReduce", AllReduce},
        {"Broadcast", Broadcast},
        {"ReduceScatter", ReduceScatter},
        {"Reduce", Reduce},
        {"AllGather", AllGather},
        {"AllToAll", AllToAll},
        {"Unknown_Collective", UnknownCollective}};

enum NCCL_P2P_Type { Send, Recv, UnknownP2P, NUM_P2P_TYPES };

static constexpr std::array<const char *, NUM_P2P_TYPES> nccl_p2p_names = {
    "Send", "Recv", "Unknown_P2P"};

} // namespace ncclsee
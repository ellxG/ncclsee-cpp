#pragma once

#include <array>
#include <map>

namespace ncclsee::v4 {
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
    "ncclAllReduce",     //
    "ncclBroadcast",     //
    "ncclReduceScatter", //
    "ncclReduce",        //
    "ncclAllGather",     //
    "ncclAllToAll",      //
    "Unknown"};

static const std::map<NCCL_Collectives, const char *> nccl_coll_map = {
    {AllReduce, "ncclAllReduce"},         //
    {Broadcast, "ncclBroadcast"},         //
    {ReduceScatter, "ncclReduceScatter"}, //
    {Reduce, "ncclReduce"},               //
    {AllGather, "ncclAllGather"},         //
    {AllToAll, "ncclAllToAll"},           //
    {UnknownCollective, "Unknown"}};

static const std::map<const char *, NCCL_Collectives> nccl_coll_map_reverse = {
    {"ncclAllReduce", AllReduce},         //
    {"ncclBroadcast", Broadcast},         //
    {"ncclReduceScatter", ReduceScatter}, //
    {"ncclReduce", Reduce},               //
    {"ncclAllGather", AllGather},         //
    {"ncclAllToAll", AllToAll},           //
    {"Unknown", UnknownCollective}};

enum NCCL_P2P_Type { Send, Recv, UnknownP2P, NUM_P2P_TYPES };

static constexpr std::array<const char *, NUM_P2P_TYPES> nccl_p2p_names = {
    "Send", //
    "Recv", //
    "Unknown_P2P"};

} // namespace ncclsee::v4
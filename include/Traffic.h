//
// Created by 10704 on 2025/10/19.
//
#pragma once
#ifndef NET_SIMULATION_TRAFFIC_H
#define NET_SIMULATION_TRAFFIC_H
#include "NetworkTopology.h"


class Traffic
{
public:
    // 业务初始化
    Traffic(NodeID src, NodeID dst, double volume)
    : src(src), dst(dst), volume(volume), volumeLeft(volume)
    {

    }



private:
    NodeID src;
    NodeID dst;
    double volume;
    double volumeLeft;
};


#endif //NET_SIMULATION_TRAFFIC_H
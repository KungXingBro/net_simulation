//
// Created by 10704 on 2025/10/13.
// 定义图结构
//

#ifndef NET_SIMULATION_GRAPH_H
#define NET_SIMULATION_GRAPH_H

#include <iostream>
#include "NetworkTopology.h"


struct PathResult
{
    std::vector<NodeID> path;
    double weight = 0.0;
    bool found = false;
};

class Graph : public NetworkTopology
{
public:
    // 计算从 src 到 dst 的最短路径（基于 Link::weight）
    PathResult shortestPath(const NodeID& src, const NodeID& dst) const;

    // 将拓扑中的节点和链路抽象成点和边
    std::vector<NodeID> getPoints(NetworkTopology& topo) const;
    std::vector<Link> getEdges(NetworkTopology& topo) const; // (src, dst)

    // =================operation================
    // 计算最短路

    // 对图进行拆分，划分子网

    //



private:
    // 构建邻接表：node -> [(neighbor, weight)]
    std::unordered_map<NodeID, std::vector<std::pair<NodeID, double>>> buildGraph() const;
};


#endif //NET_SIMULATION_GRAPH_H
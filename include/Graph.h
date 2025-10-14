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

    // 可选：提供只读访问点和边的接口（语义清晰）
    std::vector<NodeID> getPoints(NetworkTopology& topo) const;
    std::vector<Link> getEdges(NetworkTopology& topo) const; // (src, dst)


private:
    // 构建邻接表：node -> [(neighbor, weight)]
    std::unordered_map<NodeID, std::vector<std::pair<NodeID, double>>> buildGraph() const;
};


#endif //NET_SIMULATION_GRAPH_H
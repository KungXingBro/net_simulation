//
// Created by 10704 on 2025/10/13.
//

#include "../include/Graph.h"

std::vector<NodeID> Graph::getPoints(NetworkTopology& topo) const
{
    std::vector<NodeID> points;
    for (const auto& point : topo.getAllNodes())
    {
        points.push_back(point.id);
    }
    return points;
}

std::vector<Link> Graph::getEdges(NetworkTopology& topo) const
{
    std::vector<Link> edges;
    for (const auto& edge : topo.getAllLinks())
    {
        edges.push_back(edge);
    }
    return edges;
}

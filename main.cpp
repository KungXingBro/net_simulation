
#include <fstream>

#include "include/NetworkTopology.h"
#include "include/Graph.h"
#include <iomanip>
#include <iostream>

// using namespace std;

// 辅助：打印节点类型
std::string nodeTypeToString(NodeType type) {
    switch (type) {
    case NodeType::Router: return "Router";
    case NodeType::Switch: return "Switch";
    case NodeType::Host:   return "Host";
    case NodeType::Server: return "Server";
    default: return "Unknown";
    }
}


int main() {
    NetworkTopology topo;

    // 添加节点
    topo.addNode({"n1", "Core-Router", NodeType::Router, 0.0, 0.0, 0.0});
    topo.addNode({"n2", "Web-Server", NodeType::Server, 10.0, 5.0, 0.0});
    topo.addNode({"n3", "Client-PC", NodeType::Host, 20.0, 10.0, 1.5});

    // 添加链路
    topo.addLink({"l1", "n1", "n2", 1000.0, 2.5, 1.0});
    topo.addLink({"l2", "n2", "n3", 100.0, 5.0, 2.0});
    topo.addLink({"l3", "n3", "n1", 2000, 0.1, 3.0});

    std::cout << "=== initial topo ===" << std::endl;
    std::cout << "Nodes: " << topo.nodeCount() << ", Links: " << topo.linkCount() << std::endl;

    Graph g;

    std::cout << "Links: " << topo.linkCount() << std::endl;
    for (const auto& link : g.getEdges(topo))
    {
        std::cout << link.id << ": " << link.src << " -> " << link.dst
             << " | BW=" << link.bandwidth << "Mbps, Lat=" << link.latency << "ms" << std::endl;
    }
    for (const auto& point : g.getPoints(topo))
    {
        std::cout << point<< std::endl;
    }



    return 0;
}

// topo.show();    // 修改节点位置（模拟移动）
// topo.updateNodePosition("n3", 25.0, 12.0);
//
// // 修改链路带宽
// topo.updateLinkBandwidth("l1", 2000.0);
//
// // 查询节点
// if (auto node = topo.getNode("n3")) {
//     std::cout << "\nNode n3 updated position: (" << node->x << ", " << node->y << ")" << std::endl;
//     std::cout << "Speed: " << node->speed << " m/s" << std::endl;
// }
//
// // 获取 n2 的可通行链路
// std::cout << "\nOutgoing links from n1:" << std::endl;
// // std::vector<Link> result = topo.getOutgoingLinks("n1");
// // std::cout << result[0].id << " links" << std::endl;
//
//
// for (const auto& link : topo.getOutgoingLinks("n1")) {
//     std::cout << link.id << ": " << link.src << " -> " << link.dst
//          << " | BW=" << link.bandwidth << "Mbps, Lat=" << link.latency << "ms" << std::endl;
// }
//
// // 删除节点（自动清理链路）
// topo.removeNode("n3");
// std::cout << "\nAfter removing n3: Links = " << topo.linkCount() << std::endl;
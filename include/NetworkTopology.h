//
// Created by 10704 on 2025/10/13.
//
#pragma once
#ifndef NET_SIMULATION_NETWORKTOPOLOGY_H
#define NET_SIMULATION_NETWORKTOPOLOGY_H

#include <string>
#include <unordered_map>
#include <vector>
#include <optional>
#include <string_view>
#include <iostream>


using NodeID = std::string;
using LinkID = std::string;

enum class NodeType
{
    Mobile,
    Fixed,
    Router,
    Switch,
    Host,
    Server
};
struct Node
{
    NodeID id;
    std::string name;
    NodeType type;
    double x = 0.0, y = 0.0;    // 节点位置
    double speed;       // 节点移动速度
    double memoryTotal;     // 节点缓存总量
    double memoryUsed = 0.0;      // 节点已使用的内存
    std::vector<double> workFrequency = {0.0};      // 节点工作频率
};

struct Link
{
    LinkID id;
    NodeID src, dst;
    double bandwidth;
    double latency;
    double weight;
};

class NetworkTopology {
public:
    // --- 节点操作 ---
    bool addNode(const Node& node);
    bool removeNode(const NodeID& id);
    std::optional<Node> getNode(const NodeID& id) const;
    bool updateNode(const NodeID& id, const Node& newNode);
    bool updateNodePosition(const NodeID& id, double x, double y);
    std::vector<Node> getAllNodes() const;

    // --- 链路操作 ---
    bool addLink(const Link& link);
    bool removeLink(const LinkID& id);
    std::optional<Link> getLink(const LinkID& id) const;
    bool updateLink(const LinkID& id, const Link& newLink);
    bool updateLinkBandwidth(const LinkID& id, double bandwidth);
    std::vector<Link> getOutgoingLinks(const NodeID& nodeId) const;
    std::vector<Link> getAllLinks() const;

    // --- 工具 ---
    bool hasNode(const NodeID& id) const;
    bool hasLink(const LinkID& id) const;
    size_t nodeCount() const { return nodes_.size(); }
    size_t linkCount() const { return links_.size(); }
    void topoReader();      // 拓扑文件读取

    void show() const;

private:
    static std::string nodeTypeToString(NodeType type);
    std::unordered_map<NodeID, Node> nodes_;
    std::unordered_map<LinkID, Link> links_;
};



#endif //NET_SIMULATION_NETWORKTOPOLOGY_H
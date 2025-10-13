//
// Created by 10704 on 2025/10/13.
// 实现拓扑图中对节点的增删改查
//

#include "../include/NetworkTopology.h"
#include <algorithm>
// #include <iostream>
#include <ostream>
#include <iomanip>

namespace {
    // 辅助：检查链路端点是否存在
    bool endpointsExist(const std::unordered_map<std::string, Node>& nodes,
                        const std::string& src, const std::string& dst) {
        return nodes.count(src) > 0 && nodes.count(dst) > 0;
    }
}

// ---------- 节点操作 ----------
bool NetworkTopology::addNode(const Node& node) {
    if (hasNode(node.id)) return false;
    nodes_[node.id] = node;
    return true;
}

bool NetworkTopology::removeNode(const NodeID& id) {
    if (!hasNode(id)) return false;

    // 删除所有关联链路
    auto linkIt = links_.begin();
    while (linkIt != links_.end()) {
        const auto& link = linkIt->second;
        if (link.src == id || link.dst == id) {
            linkIt = links_.erase(linkIt);
        } else {
            ++linkIt;
        }
    }

    nodes_.erase(id);
    return true;
}

std::optional<Node> NetworkTopology::getNode(const NodeID& id) const {
    auto it = nodes_.find(id);
    return (it != nodes_.end()) ? std::make_optional(it->second) : std::nullopt;
}

bool NetworkTopology::updateNode(const NodeID& id, const Node& newNode) {
    if (newNode.id != id || !hasNode(id)) return false;
    nodes_[id] = newNode;
    return true;
}

bool NetworkTopology::updateNodePosition(const NodeID& id, double x, double y) {
    auto it = nodes_.find(id);
    if (it == nodes_.end()) return false;
    it->second.x = x;
    it->second.y = y;
    return true;
}

std::vector<Node> NetworkTopology::getAllNodes() const {
    std::vector<Node> result;
    result.reserve(nodes_.size());
    for (const auto& [_, node] : nodes_) {
        result.push_back(node);
    }
    return result;
}

// ---------- 链路操作 ----------
bool NetworkTopology::addLink(const Link& link) {
    if (!endpointsExist(nodes_, link.src, link.dst)) return false;
    if (hasLink(link.id)) return false;
    links_[link.id] = link;
    return true;
}

bool NetworkTopology::removeLink(const LinkID& id) {
    return links_.erase(id) > 0;
}

std::optional<Link> NetworkTopology::getLink(const LinkID& id) const {
    auto it = links_.find(id);
    return (it != links_.end()) ? std::make_optional(it->second) : std::nullopt;
}

bool NetworkTopology::updateLink(const LinkID& id, const Link& newLink) {
    if (newLink.id != id || !hasLink(id)) return false;
    if (!endpointsExist(nodes_, newLink.src, newLink.dst)) return false;
    links_[id] = newLink;
    return true;
}

bool NetworkTopology::updateLinkBandwidth(const LinkID& id, double bandwidth) {
    auto it = links_.find(id);
    if (it == links_.end()) return false;
    it->second.bandwidth = bandwidth;
    return true;
}

std::vector<Link> NetworkTopology::getOutgoingLinks(const NodeID& nodeId) const {
    std::vector<Link> result;
    for (const auto& [_, link] : links_) {
        if (link.src == nodeId) {
            result.push_back(link);
        }
    }
    return result;
}

std::vector<Link> NetworkTopology::getAllLinks() const {
    std::vector<Link> result;
    result.reserve(links_.size());
    for (const auto& [_, link] : links_) {
        result.push_back(link);
    }
    return result;
}

// ---------- 工具 ----------
bool NetworkTopology::hasNode(const NodeID& id) const {
    return nodes_.count(id) > 0;
}

bool NetworkTopology::hasLink(const LinkID& id) const {
    return links_.count(id) > 0;
}

std::string NetworkTopology::nodeTypeToString(NodeType type)
{
    switch (type)
    {
    case NodeType::Fixed: return "Fixed";
    case NodeType::Mobile: return "Mobile";
    case NodeType::Router: return "Router";
    case NodeType::Switch: return "Switch";
    case NodeType::Host: return "Host";
    case NodeType::Server: return "Server";
        default: return "unkown";
    }
}


void NetworkTopology::show() const
{
    using namespace std;

    cout << "=== Network Topology ===" << endl;
    cout << "Total Nodes: " << nodes_.size() << endl;
    cout << "Total Links: " << links_.size() << endl;
    cout << endl;

    // 打印所有节点
    if (nodes_.empty())
    {
        cout << "No nodes." << endl;
    }
    else
    {
        cout << "Nodes:" << endl;
        cout << left << setw(6) << "ID"
             << setw(15) << "Name"
             << setw(10) << "Type"
             << setw(10) << "X"
             << setw(10) << "Y"
             << "Speed" << endl;
        cout << string(55, '-') << endl;

        for (const auto& [id, node] : nodes_)
        {
            cout << left
                 << setw(6) << node.id
                 << setw(15) << node.name
                 << setw(10) << nodeTypeToString(node.type)
                 << setw(10) << fixed << setprecision(2) << node.x
                 << setw(10) << fixed << setprecision(2) << node.y
                 << fixed << setprecision(2) << node.speed << endl;
        }
    }

    cout << endl;

    // 打印所有链路
    if (links_.empty()) {
        cout << "No links." << endl;
    } else {
        cout << "Links:" << endl;
        cout << left << setw(6) << "ID"
             << setw(8) << "Src"
             << setw(8) << "Dst"
             << setw(10) << "Bandwidth"
             << setw(10) << "Latency"
             << setw(8) << "Weight"
             << "Bidir" << endl;
        cout << string(60, '-') << endl;

        for (const auto& [id, link] : links_) {
            cout << left
                 << setw(6) << link.id
                 << setw(8) << link.src
                 << setw(8) << link.dst
                 << setw(10) << fixed << setprecision(2) << link.bandwidth
                 << setw(10) << fixed << setprecision(2) << link.latency
                 << setw(8) << fixed << setprecision(2) << link.weight
                 << endl;
        }
    }
}

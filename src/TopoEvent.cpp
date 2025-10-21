#include "../include/TopoEvent.h"
#include <iostream>

AddNodeEvent::AddNodeEvent(TimePoint time, Node node)
    : Event(time), node(std::move(node)) {}

// 实际添加节点的逻辑将在调度器中完成，这里只是示例
void AddNodeEvent::execute() {
    std::cout << "Executing AddNodeEvent for node: " << node.id << std::endl;

}

RemoveNodeEvent::RemoveNodeEvent(TimePoint time, std::string nodeId)
    : Event(time), nodeId(std::move(nodeId)) {}

// 实际删除节点的逻辑将在调度器中完成，这里只是示例
void RemoveNodeEvent::execute() {
    std::cout << "Executing RemoveNodeEvent for node: " << nodeId << std::endl;

}

UpdateNodePositionEvent::UpdateNodePositionEvent(TimePoint time, std::string nodeId, double x, double y)
    : Event(time), nodeId(std::move(nodeId)), x(x), y(y) {}

// 实际更新节点位置的逻辑将在调度器中完成，这里只是示例
void UpdateNodePositionEvent::execute() {
    std::cout << "Executing UpdateNodePositionEvent for node: " << nodeId << std::endl;

}

AddLinkEvent::AddLinkEvent(TimePoint time, Link link)
    : Event(time), link(std::move(link)) {}

// 实际添加链路的逻辑将在调度器中完成，这里只是示例
void AddLinkEvent::execute() {
    std::cout << "Executing AddLinkEvent for link: " << link.id << std::endl;

}

RemoveLinkEvent::RemoveLinkEvent(TimePoint time, std::string linkId)
    : Event(time), linkId(std::move(linkId)) {}

// 实际删除链路的逻辑将在调度器中完成，这里只是示例
void RemoveLinkEvent::execute() {
    std::cout << "Executing RemoveLinkEvent for link: " << linkId << std::endl;
}

UpdateLinkBandwidthEvent::UpdateLinkBandwidthEvent(TimePoint time, std::string linkId, double bandwidth)
    : Event(time), linkId(std::move(linkId)), bandwidth(bandwidth) {}

// 实际更新链路带宽的逻辑将在调度器中完成，这里只是示例
void UpdateLinkBandwidthEvent::execute() {
    std::cout << "Executing UpdateLinkBandwidthEvent for link: " << linkId << std::endl;

}
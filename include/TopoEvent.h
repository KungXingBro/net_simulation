//
// Created by 10704 on 2025/10/14.
//

#ifndef NET_SIMULATION_TOPOEVENT_H
#define NET_SIMULATION_TOPOEVENT_H

#include "Event.h"
#include "NetworkTopology.h"
#include <string>

// 拓扑变化事件：添加节点
class AddNodeEvent : public Event
{
public:
    AddNodeEvent(TimePoint time, Node node);

    void execute() override;

private:
    Node node;
};

// 拓扑变化事件：删除节点
class RemoveNodeEvent : public Event
{
public:
    RemoveNodeEvent(TimePoint time, std::string nodeId);

    void execute() override;

private:
    std::string nodeId;
};

// 拓扑变化事件：更新节点位置
class UpdateNodePositionEvent : public Event
{
public:
    UpdateNodePositionEvent(TimePoint time, std::string nodeId, double x, double y);

    void execute() override;

private:
    std::string nodeId;
    double x, y;
};

// 拓扑变化事件：添加链路
class AddLinkEvent : public Event
{
public:
    AddLinkEvent(TimePoint time, Link link);

    void execute() override;

private:
    Link link;
};

// 拓扑变化事件：删除链路
class RemoveLinkEvent : public Event
{
public:
    RemoveLinkEvent(TimePoint time, std::string linkId);

    void execute() override;

private:
    std::string linkId;
};

// 拓扑变化事件：更新链路带宽
class UpdateLinkBandwidthEvent : public Event
{
public:
    UpdateLinkBandwidthEvent(TimePoint time, std::string linkId, double bandwidth);

    void execute() override;

private:
    std::string linkId;
    double bandwidth;
};

#endif //NET_SIMULATION_TOPOEVENT_H
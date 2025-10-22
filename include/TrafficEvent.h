//
// Created by 10704 on 2025/10/14.
//

#pragma once
#ifndef NET_SIMULATION_TRAFFICEVENT_H
#define NET_SIMULATION_TRAFFICEVENT_H

#include "Event.h"
#include <string>
#include "NetworkTopology.h"

// 业务参数
// 起始节点
// 根据graph中一些算法，计算出路径
// 根据路径和相干参数，计算出时延和丢包率。再queue队列中保护
// 业务内容（传输的消息大小，流量大小，平均包长度，再排队论中计算时延和丢包率）
using TrafficID = std::string;

struct Traffic
{
    TrafficID id;
    NodeID src, dst;		// 业务的源目节点
    double volume;			// 业务需要处理的总容量
    double volumeLeft;		// 业务待处理的剩余容量
    double bandwith;		// 链路带宽
    TimePoint starTime, endTime;		// 业务的起止时间，endtime通过计算预估得到
};

class TrafficEvent : public Event
{
public:
    TrafficEvent(TimePoint time, Traffic traffic);

    void execute() override;

private:
    Traffic traffic;
};



// 流量变化事件：增加流量
class IncreaseTrafficEvent : public Event
{
public:

    IncreaseTrafficEvent(TimePoint time, std::string nodeId, double traffic);

    void execute() override;

private:
    std::string nodeId;
    double traffic;
};

// 流量变化事件：减少流量
class DecreaseTrafficEvent : public Event
{
public:
    DecreaseTrafficEvent(TimePoint time, std::string nodeId, double traffic);

    void execute() override;

private:
    std::string nodeId;
    double traffic;
};

#endif //NET_SIMULATION_TRAFFICEVENT_H
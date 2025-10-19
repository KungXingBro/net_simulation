//
// Created by 10704 on 2025/10/14.
//
/*
 * 成员属性：
 *      时间戳：timestamp
 *      节点：
 *      链路：
 * 成员方法：
 *      拓扑事件生成
 *      拓扑事件处理
 *          节点更新
 *          链路更新
 *      拓扑事件
 *
*/

#ifndef NET_SIMULATION_TOPOEVENT_H
#define NET_SIMULATION_TOPOEVENT_H

#include "NetworkTopology.h"

enum class TopoEventType
{
    NODE_ADD,
    NODE_REMOVE,
    NODE_MODIFY,
    NODE_FAILURE,
    LINK_ADD,
    LINK_REMOVE,
    LINK_MODIFY
};

/**
 *拓扑事件类
 *谁创建   谁删除
 *拓扑事件的创建
 *拓扑事件的删除
 *1. 节点位置更新
 *2. 节点容量更新（缓存）
 *3. 节点状态更新
 *1. 链路延迟的计算
 *2. 链路权重的计算
 *3. 链路可用带宽的计算
*/
class TopoEvent
{
public:
    double timestamp;
    Node node;
    Link link;
    TopoEventType eventType;

    // 拓扑事件的创建
    void TopoEventCreate();

    // 拓扑事件的删除
    void TopoEventRelease();

    // 1. 节点位置更新
    // 2. 节点容量更新（缓存）
    // 3. 节点状态更新
    // 1. 链路延迟的计算
    // 2. 链路权重的计算
    // 3. 链路可用带宽的计算


};


#endif //NET_SIMULATION_TOPOEVENT_H
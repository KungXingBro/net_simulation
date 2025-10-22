//
// Created by 10704 on 2025/10/18.
//

#pragma once
#ifndef NET_SIMULATION_QUEUE_H
#define NET_SIMULATION_QUEUE_H

// 队列管理类
// 队列维护当前时间需要处理的若干事件，分为拓扑事件和业务事件
// 主进程开始时，初始化事件队列，拓扑队列和业务队列，分别管理，并会调用不同的函数
// 当有事件生成时，进入队列


class Queue
{
public:

    // 成员属性：时间、队列（堆）
    // 初始化队列迭代器


    // initial queue
    void topoQueueInitial();
    void trafficQueueInitial();

    // push event
    void pushTopoEvent();
    void pushTrafficEvent();

    // read queue state
    void readTopoQueueState();
    void readTrafficQueueState();

    // release queue
    void topoQueueRelease();
    void trafficQueueRelease();

};


#endif //NET_SIMULATION_QUEUE_H
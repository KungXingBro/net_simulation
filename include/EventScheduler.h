//
// Created by 10704 on 2025/10/14.
//
#pragma once
#ifndef NET_SIMULATION_EVENTSCHEDULER_H
#define NET_SIMULATION_EVENTSCHEDULER_H

#include "Event.h"
#include "NetworkTopology.h"
#include <vector>
#include <memory>
#include <queue>
#include <mutex>
#include <condition_variable>

// 用于优先队列的比较函数
struct EventComparator {
    bool operator()(const std::shared_ptr<Event>& a, const std::shared_ptr<Event>& b) {
        return a->scheduledTime > b->scheduledTime;  // 最小堆
    }
};

class EventScheduler
#pragma once
{
public:
    explicit EventScheduler(NetworkTopology& topology);
    
    void run();
    
    // 添加各种事件
    void addEvent(std::shared_ptr<Event> event);
    
    // 拓扑事件处理
    void handleTopoEvent();

    // traffic事件处理
    void handleTrafficEvent();

private:
    NetworkTopology& networkTopology;
    std::priority_queue<std::shared_ptr<Event>, std::vector<std::shared_ptr<Event>>, EventComparator> eventQueue;
    std::mutex queueMutex;
    std::condition_variable conditionVar;
    bool running = false;
};


#endif //NET_SIMULATION_EVENTSCHEDULER_H
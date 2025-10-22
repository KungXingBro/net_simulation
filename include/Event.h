//
// Created by 10704 on 2025/10/18.
//

#pragma once
#ifndef NET_SIMULATION_EVENT_H
#define NET_SIMULATION_EVENT_H
#include <chrono>

using TimePoint = std::chrono::steady_clock::time_point;

class Event
{
public:
    virtual ~Event() = default;
    virtual void execute() = 0;
    TimePoint scheduledTime;

protected:
    Event(TimePoint time) : scheduledTime(time) {}
};


#endif //NET_SIMULATION_EVENT_H
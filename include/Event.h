//
// Created by 10704 on 2025/10/18.
//

#ifndef NET_SIMULATION_EVENT_H
#define NET_SIMULATION_EVENT_H
#include <chrono>

#include "Timer.h"

using TimePoint = std::chrono::steady_clock::time_point;

class Event
{
public:
    TimePoint sheduledTime;


};


#endif //NET_SIMULATION_EVENT_H
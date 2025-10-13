//
// Created by 10704 on 2025/10/13.
//

#ifndef NET_SIMULATION_TIMER_H
#define NET_SIMULATION_TIMER_H
#include <string>
#include <chrono>
#include <thread>

class Timer
{
public:
    Timer(int interval_seconds);
    ~Timer();
    void start();
    void stop();

private:
    int interval;    // 间隔
    bool running = true;

    void onTick();

    std::string getCurrentTime() const;
};


#endif //NET_SIMULATION_TIMER_H
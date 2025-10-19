//
// Created by 10704 on 2025/10/13.
//

#ifndef NET_SIMULATION_TIMER_H
#define NET_SIMULATION_TIMER_H
#include <string>
#include <chrono>
#include <thread>

// 自定义时间类型：系统时间和仿真时间

class Timer
{
public:
    Timer(int interval_seconds);
    ~Timer();
    void start();
    void stop();
    std::string getCurrentTime() const;

    void onTick() const;

private:
    int interval;    // 间隔
    bool running = true;

};


#endif //NET_SIMULATION_TIMER_H
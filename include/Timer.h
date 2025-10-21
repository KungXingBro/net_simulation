//
// Created by 10704 on 2025/10/13.
//

#ifndef NET_SIMULATION_TIMER_H
#define NET_SIMULATION_TIMER_H
#include <string>
#include <chrono>
#include <thread>
#include <functional>

// 自定义时间类型：系统时间和仿真时间

class Timer
{
public:
    explicit Timer(int interval_ms);
    ~Timer();
    void start();
    void stop();
    std::string getCurrentTime() const;
    
    // 设置定时器回调函数
    void setOnTickCallback(std::function<void()> callback);

    // 触发函数
    void onTick() const;

private:
    int interval;    // 间隔(毫秒)
    bool running = false;
    std::function<void()> tickCallback;

};


#endif //NET_SIMULATION_TIMER_H
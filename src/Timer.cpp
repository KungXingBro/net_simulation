//
// Created by 10704 on 2025/10/13.
//

#include "../include/Timer.h"
#include <iostream>
#include <ostream>

Timer::Timer(int interval_seconds) : interval(interval_seconds), running(false) {}

Timer::~Timer()
= default;

void Timer::start()
{
    running = true;
    std::cout << "Timer start" << std::endl;

    auto next_time = std::chrono::steady_clock::now();
    while (running)
    {
        next_time += std::chrono::milliseconds(interval);

        std::this_thread::sleep_until(next_time);

        onTick();
    }
}

void Timer::stop()
{
    running = false;
}

void Timer::onTick() const
{
    std::cout << "Timer onTick" << getCurrentTime() << std::endl;
}

std::string Timer::getCurrentTime() const
{
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::string time_str = std::ctime(&now_c);
    time_str.pop_back();
    return time_str;
}


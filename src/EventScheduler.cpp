//
// Created by 10704 on 2025/10/14.
//

#include "../include/EventScheduler.h"
#include <iostream>
#include <thread>
#include <chrono>

EventScheduler::EventScheduler(NetworkTopology& topology) : networkTopology(topology) {}

void EventScheduler::run() {
    running = true;
    std::cout << "Event scheduler started..." << std::endl;

    while (running) {
        std::unique_lock<std::mutex> lock(queueMutex);
        
        // 如果队列为空，等待事件加入
        if (eventQueue.empty()) {
            conditionVar.wait(lock, [this]{ return !eventQueue.empty() || !running; });
        }
        
        // 再次检查运行状态
        if (!running) {
            break;
        }
        
        // 检查是否有到期的事件
        auto now = std::chrono::steady_clock::now();
        if (!eventQueue.empty() && eventQueue.top()->scheduledTime <= now) {
            auto event = eventQueue.top();
            eventQueue.pop();
            lock.unlock();
            
            // 执行事件
            event->execute();
        } else {
            // 如果没有到期事件，短暂休眠
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    
    std::cout << "Event scheduler stopped." << std::endl;
}

void EventScheduler::addEvent(std::shared_ptr<Event> event) {
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        eventQueue.push(event);
    }
    conditionVar.notify_one();
}

void EventScheduler::handleTopoEvent() {
    // 处理拓扑事件的具体逻辑
}

void EventScheduler::handleTrafficEvent() {
    // 处理流量事件的具体逻辑
}
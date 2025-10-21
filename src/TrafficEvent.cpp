#include "../include/TrafficEvent.h"
#include <iostream>

IncreaseTrafficEvent::IncreaseTrafficEvent(TimePoint time, std::string nodeId, double traffic)
    : Event(time), nodeId(std::move(nodeId)), traffic(traffic) {}

// 实际增加流量的逻辑将在调度器中完成，这里只是示例
void IncreaseTrafficEvent::execute() {
    std::cout << "Executing IncreaseTrafficEvent for node: " << nodeId 
              << " with traffic: " << traffic << std::endl;

}

// 实际减少流量的逻辑将在调度器中完成，这里只是示例
DecreaseTrafficEvent::DecreaseTrafficEvent(TimePoint time, std::string nodeId, double traffic)
    : Event(time), nodeId(std::move(nodeId)), traffic(traffic) {}

void DecreaseTrafficEvent::execute() {
    std::cout << "Executing DecreaseTrafficEvent for node: " << nodeId 
              << " with traffic: " << traffic << std::endl;

}
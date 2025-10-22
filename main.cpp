#include <algorithm>
#include <fstream>
#include "include/NetworkTopology.h"
#include "include/Graph.h"
#include "include/Timer.h"
#include "include/EventScheduler.h"
#include "include/TopoEvent.h"
#include "include/TrafficEvent.h"
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <nlohmann/json.hpp>


int main() {

    std::ifstream file("D:\\Study\\ProjectFile\\Heterogeneous Network Simulation System\\net-simulation\\database\\topo.json");
    if (!file.is_open())
    {
        std::cerr << "Error opening file" << std::endl;
        return 1;
    }

    nlohmann::json j;
    file >> j;
    // 逐层输出json数据
    std::cout << j.size() << std::endl;

    return 0;
}

// // 创建网络拓扑
// NetworkTopology topo;
//
// // 添加初始节点
// topo.addNode({"n1", "Core-Router", NodeType::Router, 0.0, 0.0, 0.0});
// topo.addNode({"n2", "Web-Server", NodeType::Server, 10.0, 5.0, 0.0});
// topo.addNode({"n3", "Client-PC", NodeType::Host, 20.0, 10.0, 1.5});
//
// // 添加初始链路
// topo.addLink({"l1", "n1", "n2", 1000.0, 2.5, 1.0});
// topo.addLink({"l2", "n2", "n3", 100.0, 5.0, 2.0});
//
// topo.show();
// // 创建事件调度器
// EventScheduler scheduler(topo);
//
// // 创建定时器 (1000ms间隔)
// Timer timer(1000);
//
// // 启动调度器线程
// std::thread schedulerThread([&scheduler]() {
//     scheduler.run();
// });
//
// // 启动定时器线程
// std::thread timerThread([&timer]() {
//     timer.start();
// });
//
// // 添加一些示例事件
// auto now = std::chrono::steady_clock::now();
// scheduler.addEvent(std::make_shared<AddNodeEvent>(
//     now + std::chrono::seconds(3),
//     Node{"n4", "Backup-Server", NodeType::Server, 15.0, 15.0, 0.0}
// ));
//
// scheduler.addEvent(std::make_shared<UpdateNodePositionEvent>(
//     now + std::chrono::seconds(5), "n3", 25.0, 12.0
// ));
//
// scheduler.addEvent(std::make_shared<IncreaseTrafficEvent>(
//     now + std::chrono::seconds(7), "n2", 100.0
// ));
//
// // 运行10秒后停止
// std::this_thread::sleep_for(std::chrono::seconds(10));
//
// timer.stop();
// schedulerThread.join();
// timerThread.join();
cmake_minimum_required(VERSION 4.0)
project(net_simulation)

set(CMAKE_CXX_STANDARD 17)

add_executable(net_simulation main.cpp
        src/Timer.cpp
        include/Timer.h
        src/NetworkTopology.cpp
        include/NetworkTopology.h
        src/Graph.cpp
        include/Graph.h
        src/EventScheduler.cpp
        include/EventScheduler.h
        src/TopoEvent.cpp
        include/TopoEvent.h
        src/TrafficEvent.cpp
        include/TrafficEvent.h
        src/Event.cpp
        include/Event.h
        src/Statistic.cpp
        include/Statistic.h
        src/Queue.cpp
        include/Queue.h
        src/Tool.cpp
        include/Tool.h
        src/Traffic.cpp
        include/Traffic.h
        include/ThreadPool.h
        include/Locker.h
)

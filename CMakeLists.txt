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
)

cmake_minimum_required(VERSION 3.16)
project(AirportQueueSimulator)

set(CMAKE_CXX_STANDARD 20)

add_executable(airport_queue main.cpp
        PriorityQueue.h
        PriorityQueue.cpp
        RunwayManager.h
        RunwayManager.cpp
        Filehandling.cpp
        Filehandling.h
        Flight.cpp
        Flight.h
        Staff.cpp
        Staff.h)

cmake_minimum_required(VERSION 4.3)
project(TrackNet)

set(CMAKE_CXX_STANDARD 20)

add_executable(TrackNet main.cpp
        interface.cpp
        interface.hpp)

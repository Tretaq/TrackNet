cmake_minimum_required(VERSION 3.16)
project(TrackNet CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)
add_executable(TrackNet main.cpp
        interface.cpp
        interface.hpp
        subnet.cpp
        subnet.hpp
        arp.cpp
        arp.hpp
        capture.cpp
        capture.hpp
        vendor.cpp
        vendor.hpp)
target_link_libraries(TrackNet pcap)
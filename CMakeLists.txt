cmake_minimum_required(VERSION 4.1)
project(CS2013_CoreNumeric)

set(CMAKE_CXX_STANDARD 20)

add_executable(CS2013_CoreNumeric main.cpp
        src/core_numerics.cpp
        include/core_numerics.h)

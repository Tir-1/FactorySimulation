cmake_minimum_required(VERSION 3.28)
project(FactorySimulation)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(headers)
file(GLOB SOURCES "src/*.cpp")

add_executable(FactorySimulation main.cpp
        ${SOURCES})

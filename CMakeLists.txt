cmake_minimum_required(VERSION 3.20)
project(AED_Grafos CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(grafos src/main.cpp
        src/grafo.cpp
        src/grafo.h)
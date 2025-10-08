cmake_minimum_required(VERSION 3.28.0)
set(project "Game")
project(${project})

set(CMAKE_CXX_STANDARD 17)

set(${project}_sources
    Game.cpp
    Cell.cpp
)

set(${project}_headers
    Game.h
    Cell.h
)

add_library(${project}
    STATIC
    ${${project}_sources}
    ${${project}_headers}
)

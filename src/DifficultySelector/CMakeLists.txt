cmake_minimum_required(VERSION 3.28.0)
set(project "DifficultySelector")
project(${project})

set(CMAKE_CXX_STANDARD 17)

set(${project}_sources
    DifficultySelector.cpp
)

set(${project}_headers
    DifficultySelector.h
)

add_library(${project}
    STATIC
    ${${project}_sources}
    ${${project}_headers}
)

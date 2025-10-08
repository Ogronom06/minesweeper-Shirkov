cmake_minimum_required(VERSION 3.28.0)
set(project "Minesweeper")
project(${project})

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(Game)
add_subdirectory(DifficultySelector)

find_package(SFML 2.6.1 COMPONENTS graphics REQUIRED)

add_executable(${project} Main.cpp)

target_link_libraries(${project} Game)
target_link_libraries(${project} DifficultySelector)
target_link_libraries(${project} sfml-graphics)

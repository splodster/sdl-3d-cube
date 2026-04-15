cmake_minimum_required(VERSION 3.10)
project(sdl)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)

add_executable(bin main.c)

target_link_libraries(bin PRIVATE SDL2::SDL2main SDL2::SDL2 m)


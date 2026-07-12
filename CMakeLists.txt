cmake_minimum_required(VERSION 4.2)
project(quadtree)

set(CMAKE_CXX_STANDARD 23)

add_subdirectory(vendor/raylib)
add_executable(quadtree main.cpp quadtree.h
        quadTree2D.hpp)
target_link_libraries(quadtree raylib)
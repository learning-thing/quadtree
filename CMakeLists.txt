cmake_minimum_required(VERSION 4.2)
project(quadtree)

set(CMAKE_CXX_STANDARD 23)
add_compile_options(-O3)

add_subdirectory(vendor/raylib)
add_executable(quadtree main.cpp
        quadtree3D.hpp
)

add_executable(quadtree3D main3D.cpp)
add_executable(bbtest main3DBB.cpp rlights.h BBQuadtree3D.hpp)

#//message(${OPENGL_INCLUDE_DIR})

target_link_libraries(quadtree raylib_static)
target_link_libraries(quadtree3D raylib_static)

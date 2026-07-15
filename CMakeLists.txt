cmake_minimum_required(VERSION 4.2)
project(quadtree)

set(CMAKE_CXX_STANDARD 23)

add_subdirectory(vendor/raylib)
add_executable(quadtree main.cpp quadtree.h
        quadTree2D.hpp
        quadtree3D.hpp
        cmake-build-release/rlights.h
)

add_executable(quadtree3D main3D.cpp)
add_compile_options(-O3)
#//message(${OPENGL_INCLUDE_DIR})

target_link_libraries(quadtree raylib_static)
target_link_libraries(quadtree3D raylib_static)
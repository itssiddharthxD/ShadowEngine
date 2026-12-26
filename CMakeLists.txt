cmake_minimum_required(VERSION 3.16)
project(ShadowEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(ShadowEngine
    src/main.cpp
    src/Geometry.cpp
    src/LightEngine.cpp
    src/Renderer.cpp
)

target_include_directories(ShadowEngine PRIVATE include)
target_link_libraries(ShadowEngine PRIVATE raylib)
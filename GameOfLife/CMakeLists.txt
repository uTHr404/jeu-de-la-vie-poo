
cmake_minimum_required(VERSION 3.20)

project(GameOfLife LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SFML_DIR
    "C:/Program Files/CodeBlocks/SFML-3.0.0-windows-gcc-14.2.0-mingw-64-bit/SFML-3.0.0/lib/cmake/SFML"
)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(GameOfLife
    src/main.cpp
)

target_link_libraries(GameOfLife
    PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

target_include_directories(GameOfLife
    PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

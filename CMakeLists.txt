cmake_minimum_required(VERSION 3.20)
project(edu_turtle LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(raylib)

add_library(edu_turtle_lib
    src/edu_turtle.cpp
)

target_include_directories(edu_turtle_lib
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(edu_turtle_lib
    PUBLIC raylib
)

add_executable(edu_turtle_demo
    examples/main.cpp
)

target_link_libraries(edu_turtle_demo
    PRIVATE edu_turtle_lib
)
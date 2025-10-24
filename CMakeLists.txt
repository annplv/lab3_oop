cmake_minimum_required(VERSION 3.10)
project(Lab03)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab3_oop_main
    src/main.cpp
    src/figure.cpp
    src/rectangle.cpp
    src/trapezoid.cpp
    src/rhombus.cpp
)

target_include_directories(lab3_oop_main PUBLIC include)

add_subdirectory(tests)
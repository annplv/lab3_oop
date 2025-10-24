cmake_minimum_required(VERSION 3.10)

find_package(GTest REQUIRED)

add_executable(lab3_oop_tests
    test_figures.cpp
    ../src/figure.cpp
    ../src/rectangle.cpp
    ../src/trapezoid.cpp
    ../src/rhombus.cpp
)

target_include_directories(lab3_oop_tests PUBLIC ../include)
target_link_libraries(lab3_oop_tests GTest::GTest GTest::Main)
cmake_minimum_required(VERSION 3.10)

project(CustomMemoryAllocator)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(allocator
    src/main.cpp
    src/allocator.cpp
)

add_executable(stress_test
    tests/stress_test.cpp
    src/allocator.cpp
)

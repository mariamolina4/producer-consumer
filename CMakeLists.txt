
cmake_minimum_required(VERSION 3.20)

project(producer_consumer
    VERSION 1.0
    LANGUAGES C CXX
)

cmake_policy(SET CMP0135 NEW)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Language standards
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Production library
add_library(ring_buffer
    src/ring_buffer.c
)

target_include_directories(ring_buffer
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

# GoogleTest dependency
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)

FetchContent_MakeAvailable(googletest)

# Unit tests
enable_testing()

add_executable(test_ring_buffer
    tests/fixtures/ring_buffer_fixture.cpp
    tests/test_ring_buffer_init.cpp
    tests/test_ring_buffer_write.cpp
    tests/test_ring_buffer_read.cpp
    tests/test_ring_buffer_status.cpp
)

target_include_directories(test_ring_buffer
    PRIVATE
        ${PROJECT_SOURCE_DIR}/tests/fixtures
)

target_link_libraries(test_ring_buffer
    PRIVATE
        ring_buffer
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(test_ring_buffer)

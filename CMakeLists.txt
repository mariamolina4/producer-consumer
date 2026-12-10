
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

# Dependencies
find_package(Threads REQUIRED)

# Production library
add_library(ring_buffer
    src/ring_buffer.c
    src/producer_consumer.c
)

add_library(producer_consumer::ring_buffer ALIAS ring_buffer)

target_include_directories(ring_buffer
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(ring_buffer
    PUBLIC
        Threads::Threads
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

# Ring buffer tests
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
        producer_consumer::ring_buffer
        GTest::gtest_main
)

# Producer-consumer tests
add_executable(test_producer_consumer
    tests/fixtures/producer_consumer_fixture.cpp
    tests/test_producer_consumer.cpp
)

target_include_directories(test_producer_consumer
    PRIVATE
        ${PROJECT_SOURCE_DIR}/tests/fixtures
)

target_link_libraries(test_producer_consumer
    PRIVATE
        producer_consumer::ring_buffer
        GTest::gtest_main
)

# Compiler warnings
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ring_buffer PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(test_ring_buffer PRIVATE
        -Wall -Wextra -Wpedantic
    )

    target_compile_options(test_producer_consumer PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()

# Test discovery
include(GoogleTest)

gtest_discover_tests(test_ring_buffer)
gtest_discover_tests(test_producer_consumer)

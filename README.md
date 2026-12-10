
# Producer-Consumer

A thread-safe producer-consumer library implemented in C17 using a circular buffer and POSIX threads.

The project explores low-level memory management, concurrent programming, synchronization mechanisms and software testing in C/C++.

## Features

- Circular buffer implementation with externally allocated memory.
- FIFO data management using read and write indices.
- Buffer boundary and capacity management.
- Thread-safe producer-consumer operations.
- Blocking synchronization using POSIX mutexes and condition variables.
- Support for multiple concurrent producers and consumers.
- Error handling and resource management.
- Unit and concurrency testing with GoogleTest.

## Technologies

- **C17** – Core implementation.
- **C++17** – Unit testing.
- **POSIX Threads (pthreads)** – Thread synchronization.
- **CMake** – Build system and test configuration.
- **GoogleTest** – Unit and concurrency testing.
- **GCC / G++** – Compiler toolchain.
- **GNU Make** – Alternative build workflow.
- **Git and GitHub** – Version control and repository hosting.
- **GitHub Actions** – Continuous integration.

## Project structure

```text
producer-consumer/
├── .github/
│   └── workflows/
│       └── ci.yml
├── .vscode/
├── .clang-format
├── .gitignore
├── include/
│   ├── producer_consumer.h
│   └── ring_buffer.h
├── src/
│   ├── producer_consumer.c
│   └── ring_buffer.c
├── tests/
│   ├── fixtures/
│   │   ├── producer_consumer_fixture.cpp
│   │   ├── producer_consumer_fixture.h
│   │   ├── ring_buffer_fixture.cpp
│   │   └── ring_buffer_fixture.h
│   ├── test_producer_consumer.cpp
│   ├── test_ring_buffer_init.cpp
│   ├── test_ring_buffer_read.cpp
│   ├── test_ring_buffer_status.cpp
│   └── test_ring_buffer_write.cpp
├── CMakeLists.txt
├── Makefile
└── README.md
```

## Build

The project uses CMake to configure and build the library and test executables.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
```

GoogleTest is retrieved automatically through CMake FetchContent during configuration.

The build generates:

- `ring_buffer`: static library containing the circular buffer and producer-consumer implementations.
- `test_ring_buffer`: circular buffer unit tests.
- `test_producer_consumer`: producer-consumer unit and concurrency tests.

## Run tests

Execute the complete test suite using CTest:

```bash
ctest --test-dir build --output-on-failure
```

## Continuous Integration

GitHub Actions automatically performs the following checks on pushes to `main` and pull requests targeting `main`:

1. Configure the project with CMake.
2. Build the library and test executables.
3. Execute the test suite through CTest.

## Learning objectives

- Understand circular buffer implementation and memory boundaries.
- Work with pointers, arrays and externally allocated memory.
- Apply mutexes and condition variables to coordinate concurrent threads.
- Understand race conditions and thread synchronization.
- Design and test concurrent producer-consumer systems.
- Apply modular design and error handling in C.
- Integrate unit testing and continuous integration into a C project.

## Project status

**Core implementation completed.**

The circular buffer and producer-consumer modules are implemented. The test suite contains 55 tests covering buffer operations, synchronization, edge cases and concurrent access.

Continuous integration is configured using GitHub Actions.


# Producer-Consumer

A C17 implementation of a thread-safe producer-consumer system
using a circular buffer and POSIX threads.

## Objectives

- Implement a circular buffer in C.
- Understand memory management and buffer boundaries.
- Synchronize concurrent access using pthread mutexes.
- Coordinate producer and consumer threads using condition variables.
- Test concurrent behavior and edge cases.

## Technologies

- C17
- GCC
- POSIX Threads
- GNU Make
- GDB
- Git and GitHub

## Project structure

```text
producer-consumer/
├── .github/
├── .vscode/
├── include/
├── src/
├── tests/
├── Makefile
└── README.md
```

## Build

```bash
mingw32-make
```

## Run

```bash
./build/producer_consumer.exe
```

## Clean

```bash
mingw32-make clean
```

## Status

Initial development: development environment configured.

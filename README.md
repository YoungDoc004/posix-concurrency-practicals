# POSIX Concurrency Practicals

A comprehensive set of practical sessions demonstrating concurrent programming and inter-process communication using POSIX APIs in C.

## Overview

This repository contains four practical sessions covering:

1. **Session 1: Mutex Lock Demonstration** - Learn mutual exclusion with pthread mutex locks
2. **Session 2: Producer-Consumer Simulation** - Implement classic synchronization pattern with semaphores
3. **Session 3: Semaphore Implementation in C** - Compare mutexes vs. semaphores
4. **Session 4: Shared Memory Programming** - Inter-process communication using shared memory

## Directory Structure

```
posix-concurrency-practicals/
├── session_1_mutex/          # Mutex lock demonstration
├── session_2_producer_consumer/  # Producer-consumer with semaphores
├── session_3_semaphore/      # Semaphore comparison
├── session_4_shared_memory/  # Shared memory IPC
└── README.md
```

## Requirements

- Linux/Unix operating system
- GCC compiler
- POSIX-compliant C library
- Make (optional, for easy compilation)

## Compilation & Execution

Each session has its own directory with source code. Navigate to the desired session and compile:

```bash
cd session_N_*/
gcc -o program program.c -lpthread
./program
```

Or use the Makefile if provided:

```bash
make
make run
make clean
```

## Sessions at a Glance

| Session | Topic | Key Concepts | Functions Used |
|---------|-------|--------------|------------------|
| 1 | Mutex Locks | Race conditions, mutual exclusion | `pthread_mutex_*` |
| 2 | Producer-Consumer | Synchronization, semaphores, circular buffer | `sem_init`, `sem_wait`, `sem_post` |
| 3 | Semaphore Comparison | Counting vs. binary semaphores | `sem_init`, `sem_wait`, `sem_post` |
| 4 | Shared Memory | IPC, memory segments, inter-process communication | `shmget`, `shmat`, `shmdt`, `shmctl` |

## Learning Objectives

By completing these practicals, you will understand:
- How mutexes prevent race conditions
- Synchronization mechanisms for concurrent access
- Producer-consumer problem solutions
- Semaphore types and use cases
- Shared memory for high-performance IPC
- Deadlock and synchronization issues

## Notes

- Each session includes comments explaining key concepts
- Run sessions multiple times to observe non-deterministic behavior (especially Session 1)
- Session 2 may require adjusting sleep durations to simulate different producer/consumer speeds
- Session 4 requires proper cleanup to avoid orphaned shared memory segments

## Author

Created for Operating Systems course practical sessions
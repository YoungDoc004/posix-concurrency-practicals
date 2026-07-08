# Practical Session 1: Mutex Lock Demonstration

## Objective

Demonstrate mutual exclusion using pthread mutex locks to prevent race conditions when multiple threads access a shared resource.

## Concepts

### Race Condition
A race condition occurs when multiple threads access and modify shared data without proper synchronization, leading to unpredictable results.

### Mutex (Mutual Exclusion Lock)
A mutex ensures that only one thread can access a critical section at a time.

## Implementation

This session implements two versions:
1. **Without Mutex**: Shows race condition with non-deterministic results
2. **With Mutex**: Shows correct synchronization

## Key Functions

- `pthread_mutex_init()` - Initialize a mutex
- `pthread_mutex_lock()` - Lock the mutex (blocks if already locked)
- `pthread_mutex_unlock()` - Unlock the mutex
- `pthread_mutex_destroy()` - Destroy the mutex
- `pthread_create()` - Create a new thread
- `pthread_join()` - Wait for thread completion

## Files

- `mutex_demo.c` - Main implementation with both scenarios
- `Makefile` - Compilation script
- `README.md` - This file

## Compilation

```bash
make
```

Or manually:

```bash
gcc -o mutex_demo mutex_demo.c -lpthread
```

## Execution

```bash
make run
```

Or:

```bash
./mutex_demo
```

## Expected Output

The program will run incrementing threads without mutex first, then with mutex:

```
===== WITHOUT MUTEX =====
Expected counter: 10
Actual counter: 7 (or any value < 10)
Note: Value changes on each run (non-deterministic)

===== WITH MUTEX =====
Expected counter: 10
Actual counter: 10
Note: Value is always 10 (deterministic)
```

## Key Takeaways

1. Without synchronization, shared counter produces incorrect results
2. Results vary on each execution (non-deterministic)
3. Mutexes ensure critical sections are protected
4. With mutex, results are always correct (deterministic)

## Common Issues

- **Forgetting to unlock**: Causes deadlock
- **Not initializing mutex**: Undefined behavior
- **Multiple unlocks**: Also causes errors
- **Not destroying mutex**: Resource leak

## Notes

- Try running the program 10+ times without mutex to see different results each time
- The race condition becomes more apparent with more threads or increments

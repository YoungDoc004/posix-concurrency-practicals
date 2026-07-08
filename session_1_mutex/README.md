# Practical Session 1: Mutex Lock Demonstration

## Objective
Demonstrate mutual exclusion using pthread mutex locks to prevent race conditions.

## Overview
This session shows how to:
1. Initialize a pthread_mutex_t variable
2. Create multiple threads that increment a shared counter
3. Protect the counter with mutex lock/unlock
4. Compare results with and without mutex protection

## Expected Behavior

**With Mutex Protection:**
- Final counter value = number of threads × increments per thread (deterministic)
- No race conditions

**Without Mutex Protection:**
- Final counter value < expected value (varies each run)
- Demonstrates non-deterministic behavior due to race conditions

## Key Functions

- `pthread_mutex_init()` - Initialize mutex
- `pthread_mutex_lock()` - Acquire mutex lock
- `pthread_mutex_unlock()` - Release mutex lock
- `pthread_mutex_destroy()` - Clean up mutex
- `pthread_create()` - Create a new thread
- `pthread_join()` - Wait for thread completion

## Compilation

```bash
gcc -o mutex_demo mutex_demo.c -lpthread
```

## Execution

```bash
./mutex_demo
```

## Expected Output

```
=== Mutex Lock Demonstration ===

--- Test 1: WITH Mutex Protection ---
Expected counter value: 1000000
Final counter value:   1000000
Result: CORRECT (mutex prevents race conditions)

--- Test 2: WITHOUT Mutex Protection ---
Expected counter value: 1000000
Final counter value:   842735 (varies each run)
Result: INCORRECT (race condition detected)

Conclusion: Run this test multiple times to observe the non-deterministic
behavior without mutex protection!
```

## Notes

- Run the program multiple times to observe different results in the "WITHOUT Mutex" test
- The difference between expected and actual values demonstrates the severity of race conditions
- Increasing NUM_THREADS or INCREMENTS_PER_THREAD will show more dramatic differences

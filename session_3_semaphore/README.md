# Practical Session 3: Semaphore Implementation in C

## Objective
Compare and contrast mutex locks with semaphores for protecting shared resources, demonstrating when to use each synchronization primitive.

## Overview
This session implements:
1. **Test 1**: Shared counter protected with mutex locks
2. **Test 2**: Resource pool protected with counting semaphore
3. **Test 3**: Binary semaphore vs. mutex for exclusion
4. Performance comparison between approaches

## Key Concepts

### Mutexes (Binary Exclusion)
- Use when only one thread can access a resource at a time
- Simpler semantics: locked or unlocked
- Better performance for binary exclusion
- Examples: protecting a counter, file descriptor

### Semaphores (General Synchronization)
- **Binary Semaphore**: Works like a mutex
- **Counting Semaphore**: Allows N threads to access a resource
- More flexible but slightly more overhead
- Examples: resource pools, buffer management

## Test Details

### Test 1: Mutex-Protected Counter
- Multiple threads increment a shared counter
- Protected with `pthread_mutex_lock/unlock`
- Demonstrates binary exclusion

### Test 2: Counting Semaphore Resource Pool
- Simulates a pool of resources (e.g., database connections)
- Up to N threads can use resources simultaneously
- Uses counting semaphore to track available resources
- Threads wait if no resources available

### Test 3: Binary Semaphore Comparison
- Same counter increment scenario as Test 1
- Uses binary semaphore (value 0-1) instead of mutex
- Shows that semaphore can replace mutex for binary exclusion

## Key Functions

- `pthread_mutex_init/lock/unlock/destroy()` - Mutex operations
- `sem_init/wait/post/destroy()` - Semaphore operations
- `pthread_create/join()` - Thread management

## Compilation

```bash
gcc -o semaphore_demo semaphore_demo.c -lpthread
```

## Execution

```bash
./semaphore_demo
```

## Expected Output

```
=== Practical Session 3: Semaphore Implementation ===

--- Test 1: Mutex-Protected Counter ---
Final counter: 100000
Result: ✓ CORRECT

--- Test 2: Counting Semaphore Resource Pool ---
Resources acquired successfully: 10
Result: ✓ CORRECT

--- Test 3: Binary Semaphore vs Mutex ---
Mutex result:           100000
Binary Semaphore result: 100000
Result: ✓ BOTH CORRECT

=== Analysis ===
Key Takeaways:
1. Mutexes: Best for binary exclusion (simple, efficient)
2. Counting Semaphores: Best for resource pools
3. Binary Semaphores: Can replace mutexes but less efficient
```

## When to Use What

| Scenario | Use | Reason |
|----------|-----|--------|
| Single resource, mutual exclusion | Mutex | Simpler, faster |
| Resource pool (N resources) | Counting Semaphore | Tracks available count |
| General synchronization | Semaphore | More flexible |
| Signaling between threads | Semaphore | Can have initial value 0 |

## Parameters to Adjust

- `THREADS_FOR_COUNTER` - Threads for counter test
- `INCREMENTS_PER_THREAD` - Increments per thread
- `NUM_RESOURCES` - Resources in pool
- `RESOURCE_POOL_THREADS` - Threads accessing pool

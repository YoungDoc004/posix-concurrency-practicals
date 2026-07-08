# Practical Session 2: Producer-Consumer Simulation

## Objective
Implement the classic Producer-Consumer problem using POSIX semaphores to demonstrate synchronization and coordination between concurrent processes.

## Overview
This session demonstrates:
1. Creating a circular buffer with fixed size
2. Producer thread that generates items
3. Consumer thread that consumes items
4. Using three semaphores for synchronization:
   - `mutex`: Protects buffer access (binary semaphore)
   - `empty`: Tracks empty slots (counting semaphore)
   - `full`: Tracks filled slots (counting semaphore)

## How It Works

### Synchronization Mechanism

**Producer Thread:**
1. Wait for empty slot (`sem_wait(&empty)`)
2. Lock mutex (`sem_wait(&mutex)`)
3. Add item to buffer
4. Unlock mutex (`sem_post(&mutex)`)
5. Signal item available (`sem_post(&full)`)

**Consumer Thread:**
1. Wait for item (`sem_wait(&full)`)
2. Lock mutex (`sem_wait(&mutex)`)
3. Remove item from buffer
4. Unlock mutex (`sem_post(&mutex)`)
5. Signal empty slot (`sem_post(&empty)`)

## Key Functions

- `sem_init()` - Initialize semaphore
- `sem_wait()` - Decrement semaphore (block if zero)
- `sem_post()` - Increment semaphore (wake waiting threads)
- `sem_destroy()` - Clean up semaphore
- `pthread_create()` - Create producer/consumer threads
- `pthread_join()` - Wait for thread completion

## Compilation

```bash
gcc -o producer_consumer producer_consumer.c -lpthread
```

## Execution

```bash
./producer_consumer
```

## Expected Output

```
=== Producer-Consumer Simulation ===
Buffer size: 5
Items to produce: 20

Producer: Adding item 1 (buffer: 1/5)
Consumer: Removing item 1 (buffer: 0/5)
Producer: Adding item 2 (buffer: 1/5)
...
Produced: 20 items
Consumed: 20 items
Simulation completed successfully!
```

## Key Observations

- Producer waits when buffer is full
- Consumer waits when buffer is empty
- No race conditions due to mutex protection
- Demonstrates proper thread synchronization

## Parameters to Adjust

Edit these defines in the source code:
- `BUFFER_SIZE` - Size of circular buffer (default: 5)
- `NUM_ITEMS` - Total items to produce (default: 20)
- `PRODUCER_SLEEP` - Producer sleep duration (default: 100000 µs)
- `CONSUMER_SLEEP` - Consumer sleep duration (default: 200000 µs)

Adjusting sleep times allows observing buffer filling/emptying behavior.

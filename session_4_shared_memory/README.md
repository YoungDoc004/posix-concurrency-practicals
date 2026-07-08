# Practical Session 4: Shared Memory Programming

## Objective
Demonstrate inter-process communication (IPC) using shared memory segments, allowing parent and child processes to exchange data efficiently.

## Overview
This session covers:
1. Creating shared memory segments with `shmget()`
2. Attaching memory in parent and child processes with `shmat()`
3. Writing/reading data across process boundaries
4. Synchronizing access with semaphores
5. Properly cleaning up resources with `shmdt()` and `shmctl()`

## How Shared Memory Works

### Key Steps

1. **Create Segment**: `shmget(key, size, flags)`
   - Returns segment ID
   - Flags control creation/access permissions

2. **Attach Segment**: `shmat(shmid, addr, flags)`
   - Returns pointer to shared memory
   - Can attach from multiple processes

3. **Use Memory**: Read/write as normal memory
   - Parent and child see same data
   - Changes visible across processes

4. **Detach Segment**: `shmdt(ptr)`
   - Detaches from process address space
   - Segment remains in kernel

5. **Remove Segment**: `shmctl(shmid, IPC_RMID, NULL)`
   - Deletes segment (only when no attached processes)
   - Must be done before program exits

## Data Structure

```c
struct SharedData {
    int value;           // Simple integer
    char message[128];   // Text message
    int counter;         // Counter for synchronization
};
```

## Key Functions

- `shmget()` - Get/create shared memory segment
- `shmat()` - Attach segment to process
- `shmdt()` - Detach segment from process
- `shmctl()` - Control shared memory operations
- `sem_init()` - Initialize semaphore for synchronization
- `fork()` - Create child process
- `wait()` - Wait for child process

## Programs Included

### 1. shared_memory_ipc.c
Basic shared memory example:
- Parent creates shared memory
- Parent writes data
- Child attaches and reads data
- Parent waits for child completion

### 2. multi_process_ipc.c
Advanced example with synchronization:
- Multiple processes access shared memory
- Uses semaphores for synchronization
- Demonstrates race condition prevention

## Compilation

```bash
gcc -o shared_memory_ipc shared_memory_ipc.c -lpthread
gcc -o multi_process_ipc multi_process_ipc.c -lpthread
```

Or use Makefile:
```bash
make
```

## Execution

```bash
./shared_memory_ipc
./multi_process_ipc
```

## Expected Output

### shared_memory_ipc
```
=== Shared Memory IPC Example ===
Parent (PID: 1234): Created shared memory (ID: 12345)
Parent: Writing data to shared memory
Child (PID: 1235): Attached to shared memory
Child: Read value = 42
Child: Read message = Hello from Parent!
Parent: Child finished
Parent: Cleanup complete
```

### multi_process_ipc
```
=== Multi-Process Shared Memory IPC ===
Created shared memory with semaphore protection
Process 1 writes value 100
Process 2 writes value 200
Process 3 reads value 200
...
```

## Important Notes

### Cleanup
- Always call `shmdt()` to detach
- Always call `shmctl(..., IPC_RMID, ...)` to remove
- Use `ipcrm -a` to remove orphaned segments

### IPC Keys
- Use `ftok()` to generate unique keys
- Prevents accidental sharing with other programs
- `ftok("/tmp", 'A')` generates key from path and character

### Synchronization
- Use semaphores to coordinate process access
- Prevents race conditions in shared memory
- Ensures data consistency

### Permissions
- Shared memory has Unix file permissions
- `0666` allows read/write for all users
- `0600` restricts to owner only

## Applications

- **Database Servers**: Connection pools, query caches
- **Web Servers**: Session data, configuration cache
- **Scientific Computing**: Large array sharing, data exchange
- **Real-Time Systems**: Low-latency inter-process communication
- **High-Performance Computing**: Memory-mapped data sharing

## Common Issues

### "Permission denied"
- Check process ownership
- Verify segment permissions
- May need to run as same user

### "Cannot allocate memory"
- Requested size too large
- System shared memory limit reached
- Check `/proc/sys/kernel/shmmax`

### Orphaned Segments
- Caused by not running cleanup
- Check with `ipcs -m`
- Remove with `ipcrm -m <id>`

## Parameters to Adjust

- `SHM_SIZE` - Size of shared memory segment
- `SHM_KEY` - Key for shared memory access
- `MAX_PROCESSES` - Number of processes in multi_process example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <pthread.h>

// Shared memory configuration
#define SHM_SIZE 1024
#define SHM_KEY 54321
#define NUM_PROCESSES 3
#define ITERATIONS 5

/**
 * Data structure for shared memory with synchronization
 */
struct SharedData {
    int value;                  // Shared value
    char message[256];          // Shared message
    int process_count;          // How many processes have accessed
    int total_operations;       // Total read/write operations
};

int main() {
    int shmid;
    struct SharedData *shared_data;
    pid_t pids[NUM_PROCESSES];
    sem_t *mutex;               // Semaphore for mutual exclusion
    
    printf("\n=== Practical Session 4: Shared Memory IPC (Multi-Process) ===\n\n");
    
    // ===== STEP 1: CREATE SHARED MEMORY =====
    printf("Step 1: Creating shared memory segment...\n");
    shmid = shmget(SHM_KEY, sizeof(struct SharedData), IPC_CREAT | 0666);
    
    if (shmid < 0) {
        perror("shmget failed");
        return 1;
    }
    printf("  ✓ Created shared memory (ID: %d)\n\n", shmid);
    
    // ===== STEP 2: ATTACH SHARED MEMORY (PARENT) =====
    printf("Step 2: Parent attaching to shared memory...\n");
    shared_data = (struct SharedData *)shmat(shmid, NULL, 0);
    
    if (shared_data == (void *)-1) {
        perror("shmat failed");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    printf("  ✓ Attached (PID: %d)\n\n", getpid());
    
    // ===== STEP 3: INITIALIZE SHARED DATA =====
    printf("Step 3: Initializing shared data...\n");
    shared_data->value = 0;
    strcpy(shared_data->message, "Shared memory initialized");
    shared_data->process_count = 0;
    shared_data->total_operations = 0;
    printf("  ✓ Initialized\n\n");
    
    // ===== STEP 4: CREATE NAMED SEMAPHORE FOR SYNCHRONIZATION =====
    printf("Step 4: Creating semaphore for synchronization...\n");
    
    // Remove old semaphore if it exists
    sem_unlink("/shared_mem_sem");
    
    // Create named semaphore (initial value = 1 for mutual exclusion)
    mutex = sem_open("/shared_mem_sem", O_CREAT | O_EXCL, 0644, 1);
    if (mutex == SEM_FAILED) {
        perror("sem_open failed");
        shmdt(shared_data);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    printf("  ✓ Semaphore created\n\n");
    
    // ===== STEP 5: FORK CHILD PROCESSES =====
    printf("Step 5: Creating %d child processes...\n", NUM_PROCESSES);
    
    for (int i = 0; i < NUM_PROCESSES; i++) {
        pids[i] = fork();
        
        if (pids[i] < 0) {
            perror("fork failed");
            return 1;
        }
        
        if (pids[i] == 0) {
            // ===== CHILD PROCESS =====
            int process_id = i + 1;
            struct SharedData *child_data = (struct SharedData *)shmat(shmid, NULL, 0);
            
            if (child_data == (void *)-1) {
                perror("Child shmat failed");
                exit(1);
            }
            
            printf("  Child %d (PID: %d) started\n", process_id, getpid());
            
            // Perform multiple operations
            for (int j = 0; j < ITERATIONS; j++) {
                // Acquire semaphore (wait for mutex)
                sem_wait(mutex);
                
                // Critical section: Access shared memory
                int old_value = child_data->value;
                child_data->value += process_id;
                child_data->total_operations++;
                
                printf("  Child %d: Read %d, Added %d, New value: %d (Total ops: %d)\n",
                       process_id, old_value, process_id, child_data->value,
                       child_data->total_operations);
                
                // Release semaphore (post mutex)
                sem_post(mutex);
                
                usleep(100000);  // Simulate work
            }
            
            // Detach from shared memory
            shmdt(child_data);
            exit(0);  // Child exits
        }
    }
    
    printf("  ✓ All children created\n\n");
    
    // ===== STEP 6: WAIT FOR ALL CHILDREN =====
    printf("Step 6: Parent waiting for all child processes...\n");
    
    for (int i = 0; i < NUM_PROCESSES; i++) {
        wait(NULL);
    }
    printf("  ✓ All children finished\n\n");
    
    // ===== STEP 7: VERIFY RESULTS =====
    printf("Step 7: Verifying results...\n");
    printf("  Final shared value: %d\n", shared_data->value);
    printf("  Expected value: %d\n", NUM_PROCESSES * (NUM_PROCESSES + 1) / 2 * ITERATIONS);
    printf("  Total operations: %d\n", shared_data->total_operations);
    printf("  Expected operations: %d\n\n", NUM_PROCESSES * ITERATIONS);
    
    // Verify correctness
    int expected_value = NUM_PROCESSES * (NUM_PROCESSES + 1) / 2 * ITERATIONS;
    if (shared_data->value == expected_value && 
        shared_data->total_operations == NUM_PROCESSES * ITERATIONS) {
        printf("  ✓ Results CORRECT!\n");
        printf("    Semaphore synchronization prevented race conditions.\n\n");
    } else {
        printf("  ✗ Results INCORRECT!\n\n");
    }
    
    // ===== STEP 8: CLEANUP =====
    printf("Step 8: Cleaning up resources...\n");
    
    // Close and unlink semaphore
    sem_close(mutex);
    sem_unlink("/shared_mem_sem");
    printf("  ✓ Semaphore closed and unlinked\n");
    
    // Detach shared memory
    shmdt(shared_data);
    printf("  ✓ Detached from shared memory\n");
    
    // Remove shared memory segment
    shmctl(shmid, IPC_RMID, NULL);
    printf("  ✓ Shared memory segment removed\n\n");
    
    // ===== ANALYSIS =====
    printf("=== Key Observations ===\n");
    printf("1. Multiple processes shared the SAME memory\n");
    printf("2. Semaphore prevented race conditions\n");
    printf("3. Final value equals sum of all process contributions\n");
    printf("4. Without semaphore, some updates would be lost\n");
    printf("5. Named semaphores allow synchronization across processes\n\n");
    
    printf("=== Performance Benefits ===\n");
    printf("- Zero-copy data transfer (just pointer dereference)\n");
    printf("- Much faster than pipes or sockets\n");
    printf("- Suitable for high-frequency data exchange\n");
    printf("- Ideal for real-time applications\n\n");
    
    return 0;
}

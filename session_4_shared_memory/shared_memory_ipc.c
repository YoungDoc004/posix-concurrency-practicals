#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <semaphore.h>

// Shared memory configuration
#define SHM_SIZE 1024
#define SHM_KEY 12345

/**
 * Data structure for shared memory
 * This will be placed in shared memory and accessed by multiple processes
 */
struct SharedData {
    int value;              // Simple integer value
    char message[256];      // Message buffer
    int counter;            // Counter for demonstration
};

int main() {
    int shmid;
    struct SharedData *shared_data;
    pid_t child_pid;
    
    printf("\n=== Practical Session 4: Shared Memory IPC (Basic Example) ===\n\n");
    
    // ===== STEP 1: CREATE SHARED MEMORY SEGMENT =====
    printf("Step 1: Creating shared memory segment...\n");
    
    /**
     * shmget(key, size, flags)
     * - key: IPC key for the segment
     * - size: Size of segment in bytes
     * - flags: IPC_CREAT | 0666 creates or gets segment with rw-rw-rw- permissions
     */
    shmid = shmget(SHM_KEY, sizeof(struct SharedData), IPC_CREAT | 0666);
    
    if (shmid < 0) {
        perror("shmget failed");
        return 1;
    }
    
    printf("  ✓ Shared memory created (ID: %d)\n", shmid);
    printf("  Size: %zu bytes\n", sizeof(struct SharedData));
    printf("  Key: %d\n\n", SHM_KEY);
    
    // ===== STEP 2: ATTACH SHARED MEMORY (PARENT PROCESS) =====
    printf("Step 2: Parent process attaching to shared memory...\n");
    
    /**
     * shmat(shmid, addr, flags)
     * - shmid: Shared memory ID
     * - addr: Desired address (NULL = let system choose)
     * - flags: 0 = default read/write access
     * Returns: Pointer to shared memory, or -1 on error
     */
    shared_data = (struct SharedData *)shmat(shmid, NULL, 0);
    
    if (shared_data == (void *)-1) {
        perror("shmat failed");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    
    printf("  ✓ Attached at address: %p\n", (void *)shared_data);
    printf("  Process ID (PID): %d\n\n", getpid());
    
    // ===== STEP 3: PARENT WRITES DATA =====
    printf("Step 3: Parent process writing data to shared memory...\n");
    
    shared_data->value = 42;
    strcpy(shared_data->message, "Hello from Parent Process!");
    shared_data->counter = 0;
    
    printf("  ✓ Wrote value: %d\n", shared_data->value);
    printf("  ✓ Wrote message: %s\n", shared_data->message);
    printf("  ✓ Initialized counter: %d\n\n", shared_data->counter);
    
    // ===== STEP 4: FORK CHILD PROCESS =====
    printf("Step 4: Creating child process...\n");
    
    child_pid = fork();
    
    if (child_pid < 0) {
        perror("fork failed");
        shmdt(shared_data);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    
    if (child_pid == 0) {
        // ===== CHILD PROCESS =====
        printf("Step 5: Child process (PID: %d) started\n", getpid());
        printf("  Attaching to shared memory...\n");
        
        // Child needs to attach to the same shared memory
        struct SharedData *child_data = (struct SharedData *)shmat(shmid, NULL, 0);
        
        if (child_data == (void *)-1) {
            perror("Child: shmat failed");
            exit(1);
        }
        
        printf("  ✓ Child attached at address: %p\n", (void *)child_data);
        printf("\nStep 6: Child process reading data from shared memory...\n");
        
        printf("  ✓ Read value: %d\n", child_data->value);
        printf("  ✓ Read message: %s\n", child_data->message);
        printf("  ✓ Read counter: %d\n\n", child_data->counter);
        
        // Modify shared data from child
        child_data->counter = 100;
        printf("Step 7: Child modifying counter to: %d\n\n", child_data->counter);
        
        // Child detaches from shared memory
        printf("Step 8: Child detaching from shared memory...\n");
        shmdt(child_data);
        printf("  ✓ Child detached\n\n");
        
        exit(0);  // Child exits
        
    } else {
        // ===== PARENT PROCESS (continued) =====
        printf("  ✓ Child process created (PID: %d)\n\n", child_pid);
        
        // Wait for child to complete
        printf("Step 5: Parent waiting for child process...\n");
        wait(NULL);
        printf("  ✓ Child process finished\n\n");
        
        // Check modified data
        printf("Step 6: Parent reading updated shared memory...\n");
        printf("  ✓ Value: %d\n", shared_data->value);
        printf("  ✓ Message: %s\n", shared_data->message);
        printf("  ✓ Counter (modified by child): %d\n\n", shared_data->counter);
        
        // ===== CLEANUP =====
        printf("Step 7: Parent cleaning up resources...\n");
        
        // Detach from shared memory
        if (shmdt(shared_data) < 0) {
            perror("shmdt failed");
            return 1;
        }
        printf("  ✓ Detached from shared memory\n");
        
        // Remove shared memory segment (delete it)
        if (shmctl(shmid, IPC_RMID, NULL) < 0) {
            perror("shmctl failed");
            return 1;
        }
        printf("  ✓ Shared memory segment removed\n\n");
        
        // ===== ANALYSIS =====
        printf("=== Key Observations ===\n");
        printf("1. Parent and child accessed the SAME memory location\n");
        printf("2. Changes made by child were visible to parent\n");
        printf("3. Shared memory persists until explicitly removed\n");
        printf("4. Both processes had independent copies of the pointer\n");
        printf("   but they pointed to the same kernel buffer\n");
        printf("5. This is much faster than pipes or sockets for large data\n");
        printf("   because data is not copied between processes\n\n");
        
        printf("=== Applications ===\n");
        printf("- Database connection pooling\n");
        printf("- Web server session caching\n");
        printf("- Real-time data sharing\n");
        printf("- High-performance inter-process communication\n\n");
    }
    
    return 0;
}

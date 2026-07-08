#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <string.h>

// Test 1: Mutex-Protected Counter
#define THREADS_FOR_COUNTER 4
#define INCREMENTS_PER_THREAD 25000
int counter_mutex = 0;
pthread_mutex_t counter_mutex_lock;

// Test 2: Counting Semaphore Resource Pool
#define NUM_RESOURCES 3
#define RESOURCE_POOL_THREADS 6
sem_t resource_semaphore;
int resources_available = NUM_RESOURCES;
pthread_mutex_t resource_lock;  // Protect resources_available counter

// Test 3: Binary Semaphore
#define THREADS_FOR_SEMAPHORE 4
#define INCREMENTS_PER_THREAD_SEM 25000
int counter_binary_sem = 0;
sem_t binary_semaphore;

// ===== TEST 1: Mutex-Protected Counter =====

void* increment_with_mutex(void* arg) {
    for (int i = 0; i < INCREMENTS_PER_THREAD; i++) {
        pthread_mutex_lock(&counter_mutex_lock);
        counter_mutex++;
        pthread_mutex_unlock(&counter_mutex_lock);
    }
    pthread_exit(NULL);
}

// ===== TEST 2: Counting Semaphore Resource Pool =====

void* use_resource(void* arg) {
    int thread_id = *(int*)arg;
    
    // Wait for available resource
    if (sem_wait(&resource_semaphore) != 0) {
        fprintf(stderr, "Error: sem_wait failed\n");
        pthread_exit(NULL);
    }
    
    // Acquire resource
    pthread_mutex_lock(&resource_lock);
    resources_available--;
    printf("Thread %d: Acquired resource (Available: %d/%d)\n", 
           thread_id, resources_available, NUM_RESOURCES);
    pthread_mutex_unlock(&resource_lock);
    
    // Simulate resource usage
    usleep(500000);  // 0.5 seconds
    
    // Release resource
    pthread_mutex_lock(&resource_lock);
    resources_available++;
    printf("Thread %d: Released resource (Available: %d/%d)\n", 
           thread_id, resources_available, NUM_RESOURCES);
    pthread_mutex_unlock(&resource_lock);
    
    // Signal resource availability
    sem_post(&resource_semaphore);
    
    pthread_exit(NULL);
}

// ===== TEST 3: Binary Semaphore =====

void* increment_with_binary_semaphore(void* arg) {
    for (int i = 0; i < INCREMENTS_PER_THREAD_SEM; i++) {
        sem_wait(&binary_semaphore);
        counter_binary_sem++;
        sem_post(&binary_semaphore);
    }
    pthread_exit(NULL);
}

// ===== MAIN =====

int main() {
    printf("\n=== Practical Session 3: Semaphore Implementation ===\n\n");
    
    // ===== TEST 1: MUTEX-PROTECTED COUNTER =====
    printf("--- Test 1: Mutex-Protected Counter ---\n");
    printf("Configuration:\n");
    printf("  Threads: %d\n", THREADS_FOR_COUNTER);
    printf("  Increments per thread: %d\n", INCREMENTS_PER_THREAD);
    printf("  Expected value: %d\n\n", THREADS_FOR_COUNTER * INCREMENTS_PER_THREAD);
    
    pthread_t threads[THREADS_FOR_COUNTER];
    pthread_mutex_init(&counter_mutex_lock, NULL);
    
    // Create threads
    for (int i = 0; i < THREADS_FOR_COUNTER; i++) {
        pthread_create(&threads[i], NULL, increment_with_mutex, NULL);
    }
    
    // Wait for threads
    for (int i = 0; i < THREADS_FOR_COUNTER; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("Final counter: %d\n", counter_mutex);
    if (counter_mutex == THREADS_FOR_COUNTER * INCREMENTS_PER_THREAD) {
        printf("Result: ✓ CORRECT\n\n");
    } else {
        printf("Result: ✗ INCORRECT\n\n");
    }
    
    pthread_mutex_destroy(&counter_mutex_lock);
    
    // ===== TEST 2: COUNTING SEMAPHORE RESOURCE POOL =====
    printf("--- Test 2: Counting Semaphore Resource Pool ---\n");
    printf("Configuration:\n");
    printf("  Total resources: %d\n", NUM_RESOURCES);
    printf("  Threads accessing pool: %d\n", RESOURCE_POOL_THREADS);
    printf("  Max simultaneous users: %d\n\n", NUM_RESOURCES);
    
    pthread_t pool_threads[RESOURCE_POOL_THREADS];
    int thread_ids[RESOURCE_POOL_THREADS];
    
    // Initialize semaphore and mutex
    sem_init(&resource_semaphore, 0, NUM_RESOURCES);
    pthread_mutex_init(&resource_lock, NULL);
    
    printf("Creating threads to access resource pool...\n\n");
    
    // Create threads
    for (int i = 0; i < RESOURCE_POOL_THREADS; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&pool_threads[i], NULL, use_resource, &thread_ids[i]);
        usleep(100000);  // Stagger thread creation
    }
    
    // Wait for threads
    for (int i = 0; i < RESOURCE_POOL_THREADS; i++) {
        pthread_join(pool_threads[i], NULL);
    }
    
    printf("\nResources acquired successfully: %d\n", RESOURCE_POOL_THREADS);
    if (resources_available == NUM_RESOURCES) {
        printf("Result: ✓ CORRECT (All resources released)\n\n");
    } else {
        printf("Result: ✗ INCORRECT\n\n");
    }
    
    sem_destroy(&resource_semaphore);
    pthread_mutex_destroy(&resource_lock);
    
    // ===== TEST 3: BINARY SEMAPHORE VS MUTEX =====
    printf("--- Test 3: Binary Semaphore vs Mutex ---\n");
    printf("Configuration:\n");
    printf("  Threads: %d\n", THREADS_FOR_SEMAPHORE);
    printf("  Increments per thread: %d\n", INCREMENTS_PER_THREAD_SEM);
    printf("  Expected value: %d\n\n", THREADS_FOR_SEMAPHORE * INCREMENTS_PER_THREAD_SEM);
    
    pthread_t sem_threads[THREADS_FOR_SEMAPHORE];
    
    // Initialize binary semaphore (initial value = 1)
    sem_init(&binary_semaphore, 0, 1);
    
    // Create threads
    for (int i = 0; i < THREADS_FOR_SEMAPHORE; i++) {
        pthread_create(&sem_threads[i], NULL, increment_with_binary_semaphore, NULL);
    }
    
    // Wait for threads
    for (int i = 0; i < THREADS_FOR_SEMAPHORE; i++) {
        pthread_join(sem_threads[i], NULL);
    }
    
    printf("Mutex result:           %d\n", counter_mutex);
    printf("Binary Semaphore result: %d\n", counter_binary_sem);
    
    if (counter_mutex == THREADS_FOR_COUNTER * INCREMENTS_PER_THREAD &&
        counter_binary_sem == THREADS_FOR_SEMAPHORE * INCREMENTS_PER_THREAD_SEM) {
        printf("Result: ✓ BOTH CORRECT\n\n");
    } else {
        printf("Result: ✗ INCORRECT\n\n");
    }
    
    sem_destroy(&binary_semaphore);
    
    // ===== ANALYSIS =====
    printf("=== Analysis ===\n");
    printf("\nKey Takeaways:\n");
    printf("1. Mutexes: Best for binary exclusion (simple, efficient)\n");
    printf("   - Use for protecting single critical sections\n");
    printf("   - Faster than semaphores for this use case\n");
    printf("\n2. Counting Semaphores: Best for resource pools\n");
    printf("   - Tracks N available resources\n");
    printf("   - Threads block automatically when resources exhausted\n");
    printf("   - Perfect for connection pools, thread pools, etc.\n");
    printf("\n3. Binary Semaphores: Can replace mutexes\n");
    printf("   - Functionally equivalent to mutexes\n");
    printf("   - But mutexes are more efficient and readable\n");
    printf("\n4. When to use what:\n");
    printf("   - Single resource → Mutex\n");
    printf("   - Multiple identical resources → Counting Semaphore\n");
    printf("   - General synchronization → Semaphore\n");
    printf("   - Signaling between threads → Semaphore (init=0)\n\n");
    
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

// Configuration
#define NUM_THREADS 4
#define INCREMENTS_PER_THREAD 250000

// Global counter and mutex
int counter_with_mutex = 0;
int counter_without_mutex = 0;
pthread_mutex_t mutex;

/**
 * Thread function that increments counter WITH mutex protection
 * @param arg Thread ID (unused)
 */
void* increment_with_mutex(void* arg) {
    for (int i = 0; i < INCREMENTS_PER_THREAD; i++) {
        // Acquire mutex lock before accessing shared resource
        pthread_mutex_lock(&mutex);
        
        counter_with_mutex++;  // Critical section
        
        // Release mutex lock after accessing shared resource
        pthread_mutex_unlock(&mutex);
    }
    pthread_exit(NULL);
}

/**
 * Thread function that increments counter WITHOUT mutex protection
 * This demonstrates a race condition
 * @param arg Thread ID (unused)
 */
void* increment_without_mutex(void* arg) {
    for (int i = 0; i < INCREMENTS_PER_THREAD; i++) {
        // NO PROTECTION - Race condition occurs here!
        // Multiple threads can read, modify, and write counter simultaneously
        counter_without_mutex++;
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int expected_value = NUM_THREADS * INCREMENTS_PER_THREAD;
    
    printf("\n=== Practical Session 1: Mutex Lock Demonstration ===\n\n");
    printf("Configuration:\n");
    printf("  Number of threads: %d\n", NUM_THREADS);
    printf("  Increments per thread: %d\n", INCREMENTS_PER_THREAD);
    printf("  Expected final value: %d\n\n", expected_value);
    
    // ===== TEST 1: WITH MUTEX PROTECTION =====
    printf("--- Test 1: WITH Mutex Protection ---\n");
    
    // Initialize mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        fprintf(stderr, "Error: Failed to initialize mutex\n");
        return 1;
    }
    
    // Create threads that increment WITH mutex
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, increment_with_mutex, NULL) != 0) {
            fprintf(stderr, "Error: Failed to create thread %d\n", i);
            return 1;
        }
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("Expected value:  %d\n", expected_value);
    printf("Final value:     %d\n", counter_with_mutex);
    
    if (counter_with_mutex == expected_value) {
        printf("Result: ✓ CORRECT (Mutex protected critical section)\n\n");
    } else {
        printf("Result: ✗ INCORRECT\n\n");
    }
    
    // Destroy mutex
    pthread_mutex_destroy(&mutex);
    
    // ===== TEST 2: WITHOUT MUTEX PROTECTION =====
    printf("--- Test 2: WITHOUT Mutex Protection ---\n");
    
    // Create threads that increment WITHOUT mutex
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, increment_without_mutex, NULL) != 0) {
            fprintf(stderr, "Error: Failed to create thread %d\n", i);
            return 1;
        }
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("Expected value:  %d\n", expected_value);
    printf("Final value:     %d\n", counter_without_mutex);
    
    if (counter_without_mutex == expected_value) {
        printf("Result: ✓ CORRECT (Lucky, but race condition still exists!)\n\n");
    } else {
        printf("Result: ✗ INCORRECT (Race condition detected!)\n");
        printf("Lost updates: %d\n\n", expected_value - counter_without_mutex);
    }
    
    // ===== ANALYSIS =====
    printf("=== Analysis ===\n");
    printf("The difference in results demonstrates why mutex locks are essential:\n");
    printf("\n1. WITH mutex: All increments are properly synchronized\n");
    printf("   - Each thread waits for its turn to access the counter\n");
    printf("   - Guaranteed correct result every time\n");
    printf("\n2. WITHOUT mutex: Race condition causes lost updates\n");
    printf("   - Multiple threads can read the counter before any writes it back\n");
    printf("   - Some increments are lost\n");
    printf("   - Results vary each time the program runs\n");
    printf("\nTip: Run this program multiple times to see different\n");
    printf("     results in the WITHOUT mutex test!\n\n");
    
    return 0;
}

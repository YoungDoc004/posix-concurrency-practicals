#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 10
#define NUM_INCREMENTS 1000

// Shared counter variable
int counter = 0;

// Mutex for protecting the counter
pthread_mutex_t counter_mutex;

// Flag to control whether to use mutex
int use_mutex = 0;

/**
 * Thread function: Increments the shared counter
 * This function demonstrates the race condition when mutex is not used
 */
void* increment_counter(void* arg) {
    for (int i = 0; i < NUM_INCREMENTS; i++) {
        if (use_mutex) {
            // CRITICAL SECTION WITH MUTEX
            // Lock the mutex before accessing shared data
            pthread_mutex_lock(&counter_mutex);
            
            counter++;  // Access shared resource
            
            // Unlock the mutex after accessing shared data
            pthread_mutex_unlock(&counter_mutex);
        } else {
            // CRITICAL SECTION WITHOUT MUTEX
            // This demonstrates the race condition
            counter++;  // Direct access without protection
        }
    }
    return NULL;
}

/**
 * Main function: Demonstrates mutex usage
 */
int main() {
    pthread_t threads[NUM_THREADS];
    
    printf("\n===== PRACTICAL SESSION 1: MUTEX LOCK DEMONSTRATION =====\n\n");
    
    // ==========================================
    // PART 1: WITHOUT MUTEX (Race Condition)
    // ==========================================
    printf("PART 1: Running WITHOUT MUTEX\n");
    printf("Expected counter value: %d\n", NUM_THREADS * NUM_INCREMENTS);
    printf("Creating %d threads, each incrementing counter %d times...\n\n", 
           NUM_THREADS, NUM_INCREMENTS);
    
    counter = 0;  // Reset counter
    use_mutex = 0;  // Disable mutex
    
    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_counter, NULL);
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("Counter WITHOUT mutex: %d\n", counter);
    printf("Result: %s\n", counter == NUM_THREADS * NUM_INCREMENTS ? "CORRECT" : "INCORRECT (RACE CONDITION!)");
    printf("\nNote: Without mutex, the counter value will likely be incorrect and vary on each run.\n");
    printf("This happens because multiple threads access and modify counter simultaneously.\n");
    
    printf("\n---\n\n");
    
    // ==========================================
    // PART 2: WITH MUTEX (Protected)
    // ==========================================
    printf("PART 2: Running WITH MUTEX\n");
    printf("Expected counter value: %d\n", NUM_THREADS * NUM_INCREMENTS);
    printf("Initializing mutex...\n");
    
    // Initialize the mutex
    pthread_mutex_init(&counter_mutex, NULL);
    
    counter = 0;  // Reset counter
    use_mutex = 1;  // Enable mutex
    
    printf("Creating %d threads, each incrementing counter %d times...\n\n", 
           NUM_THREADS, NUM_INCREMENTS);
    
    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, increment_counter, NULL);
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("Counter WITH mutex: %d\n", counter);
    printf("Result: %s\n", counter == NUM_THREADS * NUM_INCREMENTS ? "CORRECT" : "INCORRECT");
    printf("\nNote: With mutex, the counter is always correct because only one thread can\n");
    printf("access the critical section at a time.\n");
    
    // Destroy the mutex
    pthread_mutex_destroy(&counter_mutex);
    
    printf("\n===== SESSION 1 COMPLETE =====\n\n");
    
    printf("Key Takeaways:\n");
    printf("1. Without mutex: Race condition causes incorrect results\n");
    printf("2. Without mutex: Results are non-deterministic (vary on each run)\n");
    printf("3. With mutex: Results are always correct and deterministic\n");
    printf("4. Mutex ensures mutual exclusion in critical sections\n\n");
    
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <string.h>

// Buffer configuration
#define BUFFER_SIZE 5
#define NUM_ITEMS 20
#define PRODUCER_SLEEP 100000  // microseconds
#define CONSUMER_SLEEP 200000  // microseconds

// Circular buffer
int buffer[BUFFER_SIZE];
int front = 0;  // Points to first item
int rear = 0;   // Points to insertion point
int count = 0;  // Current items in buffer

// Semaphores
sem_t mutex;    // Binary semaphore: protects buffer access
sem_t empty;    // Counting semaphore: tracks empty slots
sem_t full;     // Counting semaphore: tracks filled slots

// Counters
int produced = 0;
int consumed = 0;

/**
 * Add item to circular buffer
 * @param item Item to add
 */
void enqueue(int item) {
    buffer[rear] = item;
    rear = (rear + 1) % BUFFER_SIZE;
    count++;
}

/**
 * Remove item from circular buffer
 * @return Item removed
 */
int dequeue() {
    int item = buffer[front];
    front = (front + 1) % BUFFER_SIZE;
    count--;
    return item;
}

/**
 * Producer thread function
 * Generates items and adds them to buffer
 */
void* producer(void* arg) {
    for (int i = 1; i <= NUM_ITEMS; i++) {
        // Wait for an empty slot
        sem_wait(&empty);
        
        // Acquire mutex to access buffer
        sem_wait(&mutex);
        
        // Critical section: add item to buffer
        enqueue(i);
        printf("Producer: Adding item %d (buffer: %d/%d)\n", i, count, BUFFER_SIZE);
        
        // Release mutex
        sem_post(&mutex);
        
        // Signal that buffer has a new item
        sem_post(&full);
        
        // Simulate production time
        usleep(PRODUCER_SLEEP);
        produced++;
    }
    
    printf("\nProducer: Finished producing %d items\n", NUM_ITEMS);
    pthread_exit(NULL);
}

/**
 * Consumer thread function
 * Removes items from buffer and consumes them
 */
void* consumer(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        // Wait for an item in buffer
        sem_wait(&full);
        
        // Acquire mutex to access buffer
        sem_wait(&mutex);
        
        // Critical section: remove item from buffer
        int item = dequeue();
        printf("Consumer: Removing item %d (buffer: %d/%d)\n", item, count, BUFFER_SIZE);
        
        // Release mutex
        sem_post(&mutex);
        
        // Signal that buffer has an empty slot
        sem_post(&empty);
        
        // Simulate consumption time
        usleep(CONSUMER_SLEEP);
        consumed++;
    }
    
    printf("\nConsumer: Finished consuming %d items\n", NUM_ITEMS);
    pthread_exit(NULL);
}

int main() {
    pthread_t producer_thread, consumer_thread;
    
    printf("\n=== Practical Session 2: Producer-Consumer Simulation ===\n\n");
    printf("Configuration:\n");
    printf("  Buffer size: %d\n", BUFFER_SIZE);
    printf("  Items to produce/consume: %d\n", NUM_ITEMS);
    printf("  Producer sleep: %d µs\n", PRODUCER_SLEEP);
    printf("  Consumer sleep: %d µs\n\n", CONSUMER_SLEEP);
    
    // Initialize semaphores
    // mutex: binary semaphore (initial value = 1)
    if (sem_init(&mutex, 0, 1) != 0) {
        fprintf(stderr, "Error: Failed to initialize mutex semaphore\n");
        return 1;
    }
    
    // empty: counting semaphore (initial value = BUFFER_SIZE)
    // Buffer starts empty, so all slots are available
    if (sem_init(&empty, 0, BUFFER_SIZE) != 0) {
        fprintf(stderr, "Error: Failed to initialize empty semaphore\n");
        return 1;
    }
    
    // full: counting semaphore (initial value = 0)
    // Buffer starts empty, so no items are available
    if (sem_init(&full, 0, 0) != 0) {
        fprintf(stderr, "Error: Failed to initialize full semaphore\n");
        return 1;
    }
    
    // Create producer thread
    if (pthread_create(&producer_thread, NULL, producer, NULL) != 0) {
        fprintf(stderr, "Error: Failed to create producer thread\n");
        return 1;
    }
    
    // Create consumer thread
    if (pthread_create(&consumer_thread, NULL, consumer, NULL) != 0) {
        fprintf(stderr, "Error: Failed to create consumer thread\n");
        return 1;
    }
    
    // Wait for both threads to complete
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);
    
    // Cleanup semaphores
    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);
    
    // Verify results
    printf("\n=== Simulation Results ===\n");
    printf("Produced: %d items\n", produced);
    printf("Consumed: %d items\n", consumed);
    printf("Buffer state: %d items\n", count);
    
    if (produced == NUM_ITEMS && consumed == NUM_ITEMS && count == 0) {
        printf("\n✓ Simulation completed successfully!\n");
        printf("All items were correctly produced and consumed.\n\n");
        return 0;
    } else {
        printf("\n✗ ERROR: Simulation failed!\n\n");
        return 1;
    }
}

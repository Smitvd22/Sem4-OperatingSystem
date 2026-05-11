#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2
#define NUM_ITEMS 10  // Each producer produces this many items

// Shared buffer
int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

// Semaphores
HANDLE empty;     // Counts empty buffer slots
HANDLE full;      // Counts filled buffer slots
HANDLE mutex;     // Binary semaphore for buffer access

DWORD WINAPI producer(LPVOID arg) {
    int producer_id = *((int *)arg);
    int item;
    
    for (int i = 0; i < NUM_ITEMS; i++) {
        // Produce item
        item = rand() % 100;
        
        // Wait if buffer is full
        WaitForSingleObject(empty, INFINITE);
        
        // Get exclusive access to buffer
        WaitForSingleObject(mutex, INFINITE);
        
        // Add item to buffer
        buffer[in] = item;
        printf("Producer %d: Insert item %d at position %d\n", producer_id, item, in);
        in = (in + 1) % BUFFER_SIZE;
        
        // Release buffer
        ReleaseSemaphore(mutex, 1, NULL);
        
        // Signal that buffer has an item
        ReleaseSemaphore(full, 1, NULL);
        
        // Sleep for a random period
        Sleep(rand() % 500);
    }
    
    printf("Producer %d completed\n", producer_id);
    free(arg);
    return 0;
}

DWORD WINAPI consumer(LPVOID arg) {
    int consumer_id = *((int *)arg);
    int item;
    
    for (int i = 0; i < (NUM_ITEMS * NUM_PRODUCERS / NUM_CONSUMERS); i++) {
        // Wait if buffer is empty
        WaitForSingleObject(full, INFINITE);
        
        // Get exclusive access to buffer
        WaitForSingleObject(mutex, INFINITE);
        
        // Remove item from buffer
        item = buffer[out];
        printf("Consumer %d: Remove item %d from position %d\n", consumer_id, item, out);
        out = (out + 1) % BUFFER_SIZE;
        
        // Release buffer
        ReleaseSemaphore(mutex, 1, NULL);
        
        // Signal that buffer has an empty slot
        ReleaseSemaphore(empty, 1, NULL);
        
        // Sleep for a random period
        Sleep(rand() % 500);
    }
    
    printf("Consumer %d completed\n", consumer_id);
    free(arg);
    return 0;
}

int main() {
    HANDLE producers[NUM_PRODUCERS];
    HANDLE consumers[NUM_CONSUMERS];
    srand((unsigned)time(NULL));
    
    // Initialize semaphores
    empty = CreateSemaphore(NULL, BUFFER_SIZE, BUFFER_SIZE, NULL);  // Buffer starts empty
    full = CreateSemaphore(NULL, 0, BUFFER_SIZE, NULL);            // Buffer starts with no items
    mutex = CreateSemaphore(NULL, 1, 1, NULL);                     // Binary semaphore for mutual exclusion
    
    printf("Producer-Consumer Problem Simulation\n");
    
    // Create producer threads
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        producers[i] = CreateThread(NULL, 0, producer, id, 0, NULL);
    }
    
    // Create consumer threads
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        consumers[i] = CreateThread(NULL, 0, consumer, id, 0, NULL);
    }
    
    // Wait for producers to finish
    WaitForMultipleObjects(NUM_PRODUCERS, producers, TRUE, INFINITE);
    
    // Wait for consumers to finish
    WaitForMultipleObjects(NUM_CONSUMERS, consumers, TRUE, INFINITE);
    
    // Close handles
    CloseHandle(empty);
    CloseHandle(full);
    CloseHandle(mutex);
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        CloseHandle(producers[i]);
    }
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        CloseHandle(consumers[i]);
    }
    
    printf("Simulation completed\n");
    
    return 0;
}
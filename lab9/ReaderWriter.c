#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_READERS 5
#define NUM_WRITERS 2
#define NUM_READS 3   // Number of times each reader reads
#define NUM_WRITES 2  // Number of times each writer writes

// Shared data
int shared_resource = 0;
int reader_count = 0;

// Semaphores
sem_t mutex;       // For updating reader_count
sem_t write_lock;  // For exclusive writing access
sem_t read_lock;   // For reader priority control

void *reader(void *arg) {
    int reader_id = *((int *)arg);
    
    for (int i = 0; i < NUM_READS; i++) {
        // Wait for a while before trying to read
        usleep(rand() % 500000);
        
        // Acquire read_lock (only important if using writer priority)
        sem_wait(&read_lock);
        
        // Enter critical section to update reader_count
        sem_wait(&mutex);
        
        // First reader acquires write_lock
        if (reader_count == 0) {
            sem_wait(&write_lock);
        }
        
        reader_count++;
        printf("Reader %d starts reading. Total readers: %d\n", reader_id, reader_count);
        
        // Exit critical section
        sem_post(&mutex);
        
        // Release read_lock
        sem_post(&read_lock);
        
        // Read the shared resource
        printf("Reader %d reads value: %d\n", reader_id, shared_resource);
        
        // Simulate reading time
        usleep(rand() % 300000);
        
        // Enter critical section to update reader_count
        sem_wait(&mutex);
        
        reader_count--;
        printf("Reader %d finishes reading. Total readers: %d\n", reader_id, reader_count);
        
        // Last reader releases write_lock
        if (reader_count == 0) {
            sem_post(&write_lock);
        }
        
        // Exit critical section
        sem_post(&mutex);
    }
    
    printf("Reader %d completed all reads\n", reader_id);
    
    free(arg);
    return NULL;
}

void *writer(void *arg) {
    int writer_id = *((int *)arg);
    
    for (int i = 0; i < NUM_WRITES; i++) {
        // Wait for a while before trying to write
        usleep(rand() % 1000000);
        
        printf("Writer %d is waiting to write\n", writer_id);
        
        // Acquire write lock - this ensures no other writer or reader is accessing
        sem_wait(&write_lock);
        
        // Update the shared resource
        shared_resource++;
        printf("Writer %d updates value to: %d\n", writer_id, shared_resource);
        
        // Simulate writing time
        usleep(rand() % 200000);
        
        printf("Writer %d finishes writing\n", writer_id);
        
        // Release write lock
        sem_post(&write_lock);
    }
    
    printf("Writer %d completed all writes\n", writer_id);
    
    free(arg);
    return NULL;
}

int main() {
    pthread_t readers[NUM_READERS];
    pthread_t writers[NUM_WRITERS];
    
    // Initialize semaphores
    sem_init(&mutex, 0, 1);
    sem_init(&write_lock, 0, 1);
    sem_init(&read_lock, 0, 1);
    
    printf("Readers-Writers Problem Simulation\n");
    
    // Create reader threads
    for (int i = 0; i < NUM_READERS; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&readers[i], NULL, reader, id);
    }
    
    // Create writer threads
    for (int i = 0; i < NUM_WRITERS; i++) {
        int *id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&writers[i], NULL, writer, id);
    }
    
    // Wait for readers to finish
    for (int i = 0; i < NUM_READERS; i++) {
        pthread_join(readers[i], NULL);
    }
    
    // Wait for writers to finish
    for (int i = 0; i < NUM_WRITERS; i++) {
        pthread_join(writers[i], NULL);
    }
    
    // Destroy semaphores
    sem_destroy(&mutex);
    sem_destroy(&write_lock);
    sem_destroy(&read_lock);
    
    printf("Final value of shared resource: %d\n", shared_resource);
    printf("Simulation completed\n");
    
    return 0;
}
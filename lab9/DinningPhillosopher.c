#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

#define NUM_PHILOSOPHERS 5
#define NUM_MEALS 3  // Number of times each philosopher will eat

// States of a philosopher
#define THINKING 0
#define HUNGRY 1
#define EATING 2

// Shared data
int state[NUM_PHILOSOPHERS];
HANDLE mutex;  // For mutual exclusion
HANDLE s[NUM_PHILOSOPHERS];  // One semaphore per philosopher

void test(int philosopher_id) {
    // Test if philosopher can eat
    if (state[philosopher_id] == HUNGRY &&
        state[(philosopher_id + NUM_PHILOSOPHERS - 1) % NUM_PHILOSOPHERS] != EATING &&
        state[(philosopher_id + 1) % NUM_PHILOSOPHERS] != EATING) {
        
        // Philosopher can eat
        state[philosopher_id] = EATING;
        
        // Print status
        printf("Philosopher %d picks up forks %d and %d and starts eating\n", 
               philosopher_id,
               philosopher_id,
               (philosopher_id + 1) % NUM_PHILOSOPHERS);
        
        // Signal philosopher's semaphore
        ReleaseSemaphore(s[philosopher_id], 1, NULL);
    }
}

void take_forks(int philosopher_id) {
    // Enter critical section
    WaitForSingleObject(mutex, INFINITE);
    
    // Set state to hungry
    state[philosopher_id] = HUNGRY;
    printf("Philosopher %d is hungry\n", philosopher_id);
    
    // Try to acquire forks
    test(philosopher_id);
    
    // Exit critical section
    ReleaseSemaphore(mutex, 1, NULL);
    
    // If couldn't get forks, wait
    if (state[philosopher_id] != EATING) {
        printf("Philosopher %d is waiting for forks\n", philosopher_id);
        WaitForSingleObject(s[philosopher_id], INFINITE);
    }
}

void put_forks(int philosopher_id) {
    // Enter critical section
    WaitForSingleObject(mutex, INFINITE);
    
    // Set state to thinking
    state[philosopher_id] = THINKING;
    printf("Philosopher %d puts down forks %d and %d and returns to thinking\n",
           philosopher_id,
           philosopher_id,
           (philosopher_id + 1) % NUM_PHILOSOPHERS);
    
    // Check if neighbors can eat now
    test((philosopher_id + NUM_PHILOSOPHERS - 1) % NUM_PHILOSOPHERS);  // Left neighbor
    test((philosopher_id + 1) % NUM_PHILOSOPHERS);  // Right neighbor
    
    // Exit critical section
    ReleaseSemaphore(mutex, 1, NULL);
}

DWORD WINAPI philosopher(LPVOID arg) {
    int philosopher_id = *((int *)arg);
    
    printf("Philosopher %d is thinking\n", philosopher_id);
    
    for (int i = 0; i < NUM_MEALS; i++) {
        // Think for a while
        Sleep(rand() % 500);
        
        // Try to get forks
        take_forks(philosopher_id);
        
        // Eat for a while
        printf("Philosopher %d is eating meal %d\n", philosopher_id, i + 1);
        Sleep(rand() % 500);
        
        // Put down forks
        put_forks(philosopher_id);
    }
    
    printf("Philosopher %d has finished all meals\n", philosopher_id);
    
    free(arg);
    return 0;
}

int main() {
    HANDLE philosophers[NUM_PHILOSOPHERS];
    srand((unsigned)time(NULL));
    
    // Initialize semaphores
    mutex = CreateSemaphore(NULL, 1, 1, NULL);
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        s[i] = CreateSemaphore(NULL, 0, 1, NULL);
    }
    
    // Initialize state
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        state[i] = THINKING;
    }
    
    printf("Dining Philosophers Problem Simulation\n");
    
    // Create philosopher threads
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        int *id = malloc(sizeof(int));
        *id = i;
        philosophers[i] = CreateThread(NULL, 0, philosopher, id, 0, NULL);
    }
    
    // Wait for all philosophers to finish
    WaitForMultipleObjects(NUM_PHILOSOPHERS, philosophers, TRUE, INFINITE);
    
    // Close handles
    CloseHandle(mutex);
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        CloseHandle(s[i]);
        CloseHandle(philosophers[i]);
    }
    
    printf("Simulation completed\n");
    
    return 0;
}
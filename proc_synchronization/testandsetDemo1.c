#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>  // For usleep (used to add small delay in busy-wait loop)

// Global flag for lock (volatile to prevent optimization by compiler)
volatile bool lock = false;

// Basic test-and-set operation
bool test_and_set(volatile bool *lock_var) {
    bool old_value = *lock_var;
    *lock_var = true;  // Set the lock
    return old_value;  // Return the previous value
}

// Critical section function
void critical_section(int thread_id) {
    printf("Thread %d entered the critical section.\n", thread_id);
    // Simulate some work in the critical section
    for (int i = 0; i < 1000000; i++);
    printf("Thread %d leaving the critical section.\n", thread_id);
}

// Thread function that attempts to acquire the lock
void* thread_func(void* arg) {
    int thread_id = *((int*) arg);

    // Wait until the lock is free (spinlock with small delay)
    while (test_and_set(&lock)) {
        // Busy-wait (spinlock) with a small delay to avoid high CPU usage
        usleep(10); // Sleep for 10 microseconds
    }

    // Enter the critical section once the lock is acquired
    critical_section(thread_id);

    // Release the lock
    lock = false;

    return NULL;
}

int main() {
    pthread_t threads[5];  // Array to hold thread IDs
    int thread_ids[5];  // Array to hold the IDs passed to threads

    // Create 5 threads
    for (int i = 0; i < 5; i++) {
        thread_ids[i] = i + 1;  // Assign thread IDs
        if (pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

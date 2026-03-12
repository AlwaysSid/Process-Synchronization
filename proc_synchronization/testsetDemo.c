#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>

// Global flag to represent whether the critical section is being used or not
volatile bool lock = false;

// The test_and_set function is a basic implementation of the atomic test-and-set operation
bool test_and_set(bool *lock_var) {
    bool old_value = *lock_var;
    *lock_var = true;  // Set the lock to true
    return old_value;
}

// Critical section function
void critical_section(int thread_id) {
    printf("Thread %d entered the critical section.\n", thread_id);
    // Simulate some work in the critical section
    for (int i = 0; i < 1000; i++);
    printf("Thread %d leaving the critical section.\n", thread_id);
}

// Thread function
void* thread_func(void* arg) {
    int thread_id = *((int*) arg);

    // Wait until the lock is free
    while (test_and_set(&lock)) {
        // Busy wait (spin lock)
    }

    // Enter the critical section
    critical_section(thread_id);

    // Release the lock
    lock = false;

    return NULL;
}

int main() {
    pthread_t threads[5];
    int thread_ids[5];

    // Create 5 threads
    for (int i = 0; i < 5; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

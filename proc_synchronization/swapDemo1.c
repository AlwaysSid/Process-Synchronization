#include <stdio.h>
#include <pthread.h>
#include <stdatomic.h>
#include <unistd.h>

atomic_int lock = ATOMIC_VAR_INIT(0);  // Shared lock variable, initialized to 0 (unlocked)

// Atomic swap function using C11 atomic_exchange
void lock_acquire() {
    while (atomic_exchange(&lock, 1) != 0) {
        // Busy wait until the lock is free
    }
}

// Unlock function
void lock_release() {
    atomic_store(&lock, 0);  // Set lock to 0 to release it
}

// Thread function to simulate work
void* thread_work(void* arg) {
    printf("Thread trying to acquire lock...\n");

    lock_acquire();
    printf("Thread has acquired the lock and is working...\n");

    // Simulate work by sleeping
    sleep(2);

    lock_release();
    printf("Thread has released the lock.\n");

    return NULL;
}

int main() {
    pthread_t threads[3];

    // Create and start threads
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, thread_work, NULL);
    }

    // Wait for threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

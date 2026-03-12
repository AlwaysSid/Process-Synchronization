#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

volatile int lock = 0;  // Shared resource (lock variable)

// Atomic swap function (simulated)
int atomic_swap(volatile int *lock_var, int new_value) {
    int old_value;
    __asm__ __volatile__(
        "xchg %0, %1" // xchg is the instruction that atomically swaps values
        : "=r" (old_value), "=m" (*lock_var)
        : "0" (new_value)
        : "memory"
    );
    return old_value;
}

// Lock function
void lock_acquire() {
    while (atomic_swap(&lock, 1) != 0) {
        // Wait for lock to be released
    }
}

// Unlock function
void lock_release() {
    lock = 0;  // Release lock by setting it back to 0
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

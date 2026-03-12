#include <stdio.h>
#include <pthread.h>

// Shared resource
int shared_resource = 0;

// Mutex for synchronization
pthread_mutex_t mutex;

void* thread_function(void* arg) {
    // Lock the mutex before entering the critical section
    pthread_mutex_lock(&mutex);

    // Critical section: access shared resource
    printf("Thread %ld is accessing the shared resource.\n", (long) arg);
    shared_resource++;
    printf("Shared resource value: %d\n", shared_resource);

    // Unlock the mutex after exiting the critical section
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    pthread_t threads[5];

    // Create multiple threads
    for (long i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void*) i);
    }

    // Wait for all threads to finish
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}

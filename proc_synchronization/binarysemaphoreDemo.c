#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

sem_t mutex;

void* thread_func(void* arg) {
    sem_wait(&mutex);  // Lock the semaphore (enter critical section)
    printf("Thread %d: Inside critical section\n", *(int*)arg);
    sleep(1);  // Simulate some work inside the critical section
    printf("Thread %d: Leaving critical section\n", *(int*)arg);
    sem_post(&mutex);  // Unlock the semaphore (exit critical section)
    return NULL;
}

int main() {
    pthread_t threads[5];
    int thread_ids[5];

    // Initialize semaphore as binary semaphore (0 or 1)
    sem_init(&mutex, 0, 1);  // 1 means only one thread can access at a time

    // Create 5 threads
    for (int i = 0; i < 5; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Join the threads
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&mutex);  // Destroy the semaphore
    return 0;
}

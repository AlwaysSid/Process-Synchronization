#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

sem_t sem;

void* thread_func(void* arg) {
    sem_wait(&sem);  // Decrement the semaphore
    printf("Thread %d: Inside critical section\n", *(int*)arg);
    sleep(1);  // Simulate some work inside the critical section
    printf("Thread %d: Leaving critical section\n", *(int*)arg);
    sem_post(&sem);  // Increment the semaphore
    return NULL;
}

int main() {
    pthread_t threads[5];
    int thread_ids[5];

    // Initialize semaphore with 2 resources
    sem_init(&sem, 0, 2);  // 2 is the initial count of the semaphore

    // Create 5 threads
    for (int i = 0; i < 5; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    // Join the threads
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&sem);  // Destroy the semaphore
    return 0;
}

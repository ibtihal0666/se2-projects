#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

pthread_mutex_t forks[N];
sem_t room;

void* philosopher(void* arg) {

    int id = *(int*)arg;

    int left = id;
    int right = (id + 1) % N;

    sem_wait(&room);

    pthread_mutex_lock(&forks[left]);

    pthread_mutex_lock(&forks[right]);

    printf("P%d is eating\n", id);

    sleep(1);

    pthread_mutex_unlock(&forks[left]);

    pthread_mutex_unlock(&forks[right]);

    sem_post(&room);

    printf("P%d finished eating\n", id);

    return NULL;
}

int main() {

    pthread_t threads[N];
    int ids[N];

    sem_init(&room, 0, 4);

    for (int i = 0; i < N; i++) {
        pthread_mutex_init(&forks[i], NULL);
    }

    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, philosopher, &ids[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&room);

    for (int i = 0; i < N; i++) {
        pthread_mutex_destroy(&forks[i]);
    }

    return 0;
}
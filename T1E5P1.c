#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define N 5

pthread_mutex_t forks[N];

void* philosopher(void* arg) {

    int id = *(int*)arg;

    int left = id;
    int right = (id + 1) % N;

    pthread_mutex_lock(&forks[left]);

    printf("P%d takes left fork\n", id);

    sleep(1);

    pthread_mutex_lock(&forks[right]);

    printf("P%d takes right fork\n", id);

    printf("P%d is eating\n", id);

    sleep(1);

    pthread_mutex_unlock(&forks[left]);
    pthread_mutex_unlock(&forks[right]);

    printf("P%d finished eating\n", id);

    return NULL;
}

int main() {

    pthread_t threads[N];
    int ids[N];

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

    for (int i = 0; i < N; i++) {
        pthread_mutex_destroy(&forks[i]);
    }

    return 0;
}
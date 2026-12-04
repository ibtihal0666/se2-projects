#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int read_count = 0;

sem_t mutex;
sem_t rw_mutex;
sem_t turnstile;

void* reader(void* arg)
{
    int id = *(int*)arg;

    sem_wait(&turnstile);// ki chghol bab yodkhl ida ma kayn 7ta wa7d ida kayn writer ystnah
    sem_post(&turnstile);// yokhrj direct ida ma kayn 7ta wa7d ida kayn writer ystnah

    sem_wait(&mutex);

    read_count++;

    if (read_count == 1)
    {
        sem_wait(&rw_mutex);
    }

    printf("Reader %d starts reading.\n", id);
    printf("Active readers: %d\n", read_count);

    sem_post(&mutex);

    sleep(2);

    sem_wait(&mutex);

    read_count--;

    printf("Reader %d finishes reading.\n", id);
    printf("Active readers: %d\n", read_count);

    if (read_count == 0)
    {
        sem_post(&rw_mutex);
    }

    sem_post(&mutex);

    return NULL;
}

void* writer(void* arg)
{
    int id = *(int*)arg;

    sleep(1);

    sem_wait(&turnstile);// yodkkhl ll bab ida kayn reader yodkhl 9blo

    sem_wait(&rw_mutex);// hna yodkhl l database

    printf("Writer %d starts writing.\n", id);

    sleep(3);

    printf("Writer %d finishes writing.\n", id);

    sem_post(&rw_mutex);

    sem_post(&turnstile);

    return NULL;
}

int main()
{
    pthread_t readers[4];
    pthread_t writers[2];

    int reader_id[4] = {1, 2, 3, 4};
    int writer_id[2] = {1, 2};

    sem_init(&mutex, 0, 1);
    sem_init(&rw_mutex, 0, 1);
    sem_init(&turnstile, 0, 1);

    for (int i = 0; i < 4; i++)
    {
        pthread_create(&readers[i], NULL, reader, &reader_id[i]);
    }

    for (int i = 0; i < 2; i++)
    {
        pthread_create(&writers[i], NULL, writer, &writer_id[i]);
    }

    for (int i = 0; i < 4; i++)
    {
        pthread_join(readers[i], NULL);
    }

    for (int i = 0; i < 2; i++)
    {
        pthread_join(writers[i], NULL);
    }

    sem_destroy(&mutex);
    sem_destroy(&rw_mutex);
    sem_destroy(&turnstile);

    return 0;
}
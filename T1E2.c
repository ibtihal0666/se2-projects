#include <stdio.h>
#include <stdlib.h>// exit function
#include <pthread.h>
#include <semaphore.h>// semaphores library
#include <unistd.h>// usleep function
#include <string.h>

#define N 5
int buffer[N];// buffer of size N=5
int in = 0;
int out = 0;
int count = 0;
int consumed = 0;// jobs number li dahom l consumer mn li bda lprogram

sem_t empty;
sem_t full;
sem_t mutex;


void check_sem(int result, char *message)// check semaphore ida ma fih 7ta error wla la ida fih yktb msg wydir exit ll pgm
{
    if (result == -1)// ida rj3 1 m3naha kayn error w mamchtch function so 7bs
    {
        perror(message);// yktb msg bli kayn error example "sem_wait empty: Invalid argument "
        exit(EXIT_FAILURE);
    }
}


void check_thread(int result, char *message)// check thread ida ma fih 7ta error wla la ida fih yktb msg wydir exit ll pgm
{
    if (result != 0)
    {
        printf("Error: %s\n", message);
        exit(EXIT_FAILURE);
    }
}


void *producer(void *arg)
{
    int p = *(int *)arg;// producer number w arg hada nfso li fi l main yrj3 hna bach ykhdm bih

    for (int j = 1; j <= 8; j++)
    {
        int job = p * 100 + j;

        check_sem(sem_wait(&empty), "sem_wait empty");// ida kayn empty f buffer ykhdm wla la ida empty = 0  ma kaynch yb9a ystna
        check_sem(sem_wait(&mutex), "sem_wait mutex");// ida kayn mutex f buffer ykhdm wla la ida ma kaynch yb9a ystna ida = 1 kayn li rah khdm ida = 0 ma kaynch li rah khdm

        buffer[in] = job;// y7t l job f buffer f position in
        in = (in + 1) % N;// yro7 l position jaya f buffer w %N nrj3 ll bdya i da wslna l l7d l5r f buffer y3ni circular buffer
        count++;// yzid y3ni ch7al kayn jobs f buffer

        printf("Producteur %d depose P%d-J%d\n",p, job / 100, job % 100);// par example: Producteur 1 depose P1-J1 p1 producer number job/100=1 w J1 job number job%100=1

        check_sem(sem_post(&mutex), "sem_post mutex");// ki y7rr l mutex ygolhom kmlt bach consumer ykhdm tani
        check_sem(sem_post(&full), "sem_post full");// ygolhom kayn job jdid fl buffer bach consumer ykhdm

        usleep(100000);// y7bs khdma bach mtdkhlch thread okhra tkhdm bch mttkhltch
    }

    return NULL;// trj3 NULL bli kmlna khdma 
}

void *consumer(void *arg)
{
    int c = *(int *)arg;

    for (int j = 1; j <= 12; j++)
    {
        check_sem(sem_wait(&full), "sem_wait full");
        check_sem(sem_wait(&mutex), "sem_wait mutex");

        int job = buffer[out];

        out = (out + 1) % N;
        count--;
        consumed++;

        printf("Consommateur %d prend P%d-J%d\n",c, job / 100, job % 100);

        check_sem(sem_post(&mutex), "sem_post mutex");
        check_sem(sem_post(&empty), "sem_post empty");

        usleep(150000);
    }

    return NULL;
}

int main()
{
    pthread_t producers[3];
    pthread_t consumers[2];

    int p[3] = {1, 2, 3};
    int c[2] = {1, 2};

    check_sem(sem_init(&empty, 0, N), "sem_init empty");
    check_sem(sem_init(&full, 0, 0), "sem_init full");
    check_sem(sem_init(&mutex, 0, 1), "sem_init mutex");

    for (int i = 0; i < 2; i++)
    {
        check_thread(
            pthread_create(&consumers[i], NULL, consumer, &c[i]),
            "pthread_create consumer"
        );
    }

    for (int i = 0; i < 3; i++)
    {
        check_thread(
            pthread_create(&producers[i], NULL, producer, &p[i]),
            "pthread_create producer"
        );
    }

    for (int i = 0; i < 3; i++)
    {
        check_thread(
            pthread_join(producers[i], NULL),
            "pthread_join producer"
        );
    }

    for (int i = 0; i < 2; i++)
    {
        check_thread(
            pthread_join(consumers[i], NULL),
            "pthread_join consumer"
        );
    }

    printf("\nTotal consumed jobs = %d\n", consumed);
    printf("Final buffer count = %d\n", count);

    check_sem(sem_destroy(&empty), "sem_destroy empty");
    check_sem(sem_destroy(&full), "sem_destroy full");
    check_sem(sem_destroy(&mutex), "sem_destroy mutex");// ki nkmlo kolchi n7dfo l semaphores bach ma yb9awch f memory

    return 0;
}
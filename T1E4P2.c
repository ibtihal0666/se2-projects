#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;

void* T1(void* arg)
{
    pthread_mutex_lock(&A);// y7jd A mb3d b m3d ki tji T2 tlga A ma7joz tstna 7tan ykml T1 bihom bch tkhdm hiya
    printf("T1 locked A\n");

    sleep(1);

    pthread_mutex_lock(&B);
    printf("T1 locked B\n");

    printf("T1 is working\n");

    pthread_mutex_unlock(&B);
    pthread_mutex_unlock(&A);

    return NULL;
}

void* T2(void* arg)
{
    pthread_mutex_lock(&A);
    printf("T2 locked A\n");

    sleep(1);

    pthread_mutex_lock(&B);
    printf("T2 locked B\n");

    printf("T2 is working\n");

    pthread_mutex_unlock(&B);
    pthread_mutex_unlock(&A);

    return NULL;// psq rahi void*
}

int main()
{
    pthread_t thread1, thread2;

    pthread_create(&thread1, NULL, T1, NULL);
    pthread_create(&thread2, NULL, T2, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    pthread_mutex_destroy(&A);
    pthread_mutex_destroy(&B);

    return 0;
}
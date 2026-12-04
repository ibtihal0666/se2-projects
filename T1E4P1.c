#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;// drna mutex w wjdnah direct bch ykhdm
pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;

void* T1(void* arg) {
    pthread_mutex_lock(&A);// T1 ydkhl ll mutex A wyghl9ha
    printf("T1 locked A\n");// ghl9ha

    sleep(1);// ystna 1 sec bch ykhrj

    pthread_mutex_lock(&B);// ida B fargha yodkhl w yghl9ha
    printf("T1 locked B\n");// ghl9 B

    pthread_mutex_unlock(&B);// n7rr
    pthread_mutex_unlock(&A);

    return NULL;
}

void* T2(void* arg) {
    pthread_mutex_lock(&B);// KIF KIF
    printf("T2 locked B\n");

    sleep(1);

    pthread_mutex_lock(&A);
    printf("T2 locked A\n");

    pthread_mutex_unlock(&A);
    pthread_mutex_unlock(&B);

    return NULL;
}

int main() {
    pthread_t thread1, thread2;

    pthread_create(&thread1, NULL, T1, NULL);
    pthread_create(&thread2, NULL, T2, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    pthread_mutex_destroy(&A);
    pthread_mutex_destroy(&B);

    return 0;
}// 9adr ysra deadlock psq T1 rahi tkhdm b A lwl w T2 rahi tkhdm b B lwl mb3d ki yji ytbadlo mygdroch psq rahom kol wa7d ystna
// f lokhr yokhrj aya yb9aw hkk
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int read_count = 0;

sem_t mutex;// sem_t m3naha drna mutex bach y7mi l read_count
sem_t rw_mutex;// sem_t bch y7mi databases bch li y9ra lokhr ma yktbch

void* reader(void* arg)// fonction return type void wtst9bl void 3lach psq thread tkhdm b fonction li return type void w t9bl void* argument
{
    int id = *(int*)arg;// arg yjib r9m al reader y7wlo l pointer l int bach y9ra r9m al reader ykhdm biha f printf

    sem_wait(&mutex);// read_count yzid b 1

    read_count++;

    if (read_count == 1)// ki yodkhl awl reader ych l rw_mutex bach ma yktbch writer
    {
        sem_wait(&rw_mutex);// chdha
    }

    printf("Reader %d starts reading.\n", id);// yktb bli rah bda w rah reader y9ra
    printf("Active readers: %d\n", read_count);

    sem_post(&mutex);// y7rr read_count

    sleep(2);// y9ra 2sec mb3d ykhrj ykml

    sem_wait(&mutex);// yn9s b 1 bli kml 9raya

    read_count--;

    printf("Reader %d finishes reading.\n", id);// kml 9raya
    printf("Active readers: %d\n", read_count);

    if (read_count == 0)// ki ywsl l 0 m3naha mab9a 7ta reader 
    {
        sem_post(&rw_mutex);// y7rr rw_mutex bach y9dr writer yktb
    }

    sem_post(&mutex);// y7rr read_count b3d ma n9s b 1

    return NULL;
}

void* writer(void* arg)
{
    int id = *(int*)arg;

    sleep(1);

    sem_wait(&rw_mutex);

    printf("Writer %d starts writing.\n", id);

    sleep(3);

    printf("Writer %d finishes writing.\n", id);

    sem_post(&rw_mutex);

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

    for (int i = 0; i < 4; i++)
    {
        pthread_create(&readers[i], NULL, reader, &reader_id[i]);// &readers[i] y3ni number of thread w &reader_id[i] y3ni reader id li r7 tst9blo function bch ydir printf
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

    return 0;
}
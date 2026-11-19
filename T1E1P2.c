#include<stdio.h>
#include<pthread.h>

    int balance=10000;
    int rejected=0;
    int successful_transactions=0;
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
    void* worker1(void* arg){
        for(int i=0;i<2000;i++){
            pthread_mutex_lock(&mutex);
            balance = balance+10;
            successful_transactions++;
            pthread_mutex_unlock(&mutex);
        }
        return NULL;
    }

    void* worker2(void* arg){
        for(int i=0;i<1500;i++){
            pthread_mutex_lock(&mutex);
            if(balance>=5){
                balance = balance-5;
                successful_transactions++;
            }else
            {
                rejected++;
            }
            pthread_mutex_unlock(&mutex);
        }
        return NULL;
    }

    void* worker3(void* arg){
        for(int i=0;i<1000;i++){
            pthread_mutex_lock(&mutex);
            balance = balance + 20;
            successful_transactions++;
            pthread_mutex_unlock(&mutex);
        }
        return NULL;
    }

    void* worker4(void* arg){
        for(int i=0;i<1000;i++){
            pthread_mutex_lock(&mutex);
            if(balance>=10){
                balance = balance-10;
                successful_transactions++;
            }else
            {
                rejected++;
            }
            pthread_mutex_unlock(&mutex);
        }
        return NULL;
    }

 int main(){
    pthread_t t1,t2,t3,t4;
    pthread_create(&t1,NULL,worker1,NULL);
    pthread_create(&t2,NULL,worker2,NULL);
    pthread_create(&t3,NULL,worker3,NULL);
    pthread_create(&t4,NULL,worker4,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    pthread_join(t3,NULL);
    pthread_join(t4,NULL);

    printf("Balance = %d\n",balance);
    printf("Rejected = %d\n",rejected);
    printf("Successful Transactions = %d\n",successful_transactions);
              return 0;
            }

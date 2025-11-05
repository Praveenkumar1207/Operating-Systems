#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define THREADS 5
#define INCREMENTS 100000

long counter = 0;
pthread_mutex_t lock;

void* inc_func(void* arg){
    for(int i=0;i<INCREMENTS;i++){
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void){
    pthread_t t[THREADS];
    pthread_mutex_init(&lock, NULL);
    for(int i=0;i<THREADS;i++) if(pthread_create(&t[i], NULL, inc_func, NULL)!=0){ perror("create"); return 1; }
    for(int i=0;i<THREADS;i++) pthread_join(t[i], NULL);
    pthread_mutex_destroy(&lock);
    printf("Final counter (expected %d): %ld\n", THREADS*INCREMENTS, counter);
    return 0;
}

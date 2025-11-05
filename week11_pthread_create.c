#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void* thread_func(void* arg){
    char *msg = (char*)arg;
    for(int i=0;i<5;i++){
        printf("Thread: %s (%d)\n", msg, i+1);
        sleep(1);
    }
    return NULL;
}

int main(void){
    pthread_t tid;
    const char *message = "Hello from thread";
    if(pthread_create(&tid, NULL, thread_func, (void*)message) != 0){ perror("pthread_create"); return 1; }
    printf("Main: waiting for thread to finish\n");
    pthread_join(tid, NULL);
    printf("Thread finished\n");
    return 0;
}

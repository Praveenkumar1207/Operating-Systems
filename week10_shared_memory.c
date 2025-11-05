#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>        
#include <fcntl.h>           
#include <string.h>
#include <sys/wait.h>

int main(void){
    const char *name = "/my_shm_example";
    const size_t SIZE = 4096;
    int shm_fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    if(shm_fd == -1){ perror("shm_open"); return 1; }
    if(ftruncate(shm_fd, SIZE) == -1){ perror("ftruncate"); return 1; }
    void *ptr = mmap(0, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if(ptr == MAP_FAILED){ perror("mmap"); return 1; }
    pid_t pid = fork();
    if(pid < 0){ perror("fork"); return 1; }
    if(pid == 0){
        // child: read after brief wait
        sleep(1);
        printf("Child reads: %s\n", (char*)ptr);
        // cleanup child
        munmap(ptr, SIZE); close(shm_fd); return 0;
    } else {
        // parent: write
        char msg[100];
        printf("Enter message to write to shared memory: ");
        if(!fgets(msg, sizeof(msg), stdin)) msg[0]=0;
        msg[strcspn(msg,"\n")]=0;
        strcpy((char*)ptr, msg);
        wait(NULL);
        // parent cleanup
        munmap(ptr, SIZE); close(shm_fd); shm_unlink(name);
    }
    return 0;
}

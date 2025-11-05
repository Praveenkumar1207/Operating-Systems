#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void){
    pid_t pid = fork();
    if(pid < 0){ perror("fork"); return 1; }
    if(pid == 0){
        // child: replace with /bin/ls (or any command)
        char *args[] = {"ls", "-l", NULL};
        printf("Child (%d): exec ls -l\n", getpid());
        execvp("ls", args);
        perror("execvp failed"); exit(2);
    } else {
        // parent
        int status;
        printf("Parent (%d): waiting for child %d\n", getpid(), pid);
        waitpid(pid, &status, 0);
        if(WIFEXITED(status)) printf("Child exited with code %d\n", WEXITSTATUS(status));
        else printf("Child terminated abnormally\n");
    }
    return 0;
}

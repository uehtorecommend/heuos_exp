#define __LIBRARY__
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(void)
{
    int pid, reaped, status;
    printf("PARENT pid=%d start\n", getpid());
    pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        printf("CHILD pid=%d before execve\n", getpid());
        execve("new", NULL, NULL);
        perror("execve");
        return 127;
    }
    reaped = wait(&status);
    printf("PARENT pid=%d reaped=%d child=%d exit=%d\n",
           getpid(), reaped, pid, WEXITSTATUS(status));
    return (reaped == pid && (_LOW(status)==0)
            && WEXITSTATUS(status) == 0) ? 0 : 1;
}

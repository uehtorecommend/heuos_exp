#define __LIBRARY__
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(void)
{
    int pid;
    printf("PID:%d parent process start.\n", getpid());
    pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        printf("PID:%d child process start.\n", getpid());
        printf("PID:%d child process exit.\n", getpid());
        return 0;
    }
    wait(NULL);
    printf("PID:%d parent process continue.\n", getpid());
    printf("PID:%d parent process exit.\n", getpid());
    return 0;
}

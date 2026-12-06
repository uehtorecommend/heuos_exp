#define __LIBRARY__
#include <stdio.h>
#include <unistd.h>
int main(void)
{
    printf("PID:%d old process start.\n", getpid());
    execve("new", NULL, NULL);
    printf("PID:%d old process exit.\n", getpid());
    perror("execve");
    return 1;
}

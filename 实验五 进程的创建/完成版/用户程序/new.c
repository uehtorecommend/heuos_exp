#define __LIBRARY__
#include <stdio.h>
#include <unistd.h>
int main(void)
{
    printf("PID:%d new process.\n", getpid());
    return 0;
}

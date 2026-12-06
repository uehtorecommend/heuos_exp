#define __LIBRARY__
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main(void)
{
    int i, pid, status, made = 0, reaped = 0, ok = 0;
    printf("PARENT pid=%d target=10\n", getpid());
    for (i = 0; i < 10; i++) {
        pid = fork();
        if (pid < 0) { perror("fork"); break; }
        if (pid == 0) {
            printf("CHILD index=%d pid=%d ppid=%d\n",
                   i + 1, getpid(), getppid());
            _exit(i+1);
        }
        made++;
    }
    while (reaped < made) {
        pid = wait(&status);
        if (pid < 0) { perror("wait"); break; }
        reaped++;
        if ((_LOW(status)==0) && WEXITSTATUS(status) >= 1
            && WEXITSTATUS(status) <= 10) ok++;
    }
    printf("PARENT pid=%d created=%d reaped=%d status_ok=%d\n",
           getpid(), made, reaped, ok);
    return (made == 10 && reaped == 10 && ok == 10) ? 0 : 1;
}

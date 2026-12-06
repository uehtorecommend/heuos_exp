#define __LIBRARY__
#include<stdio.h>
#include<unistd.h>
int main(int argc, char* argv[])
{
	int pid,i;
	printf("PID:%d parent process start.\n",getpid());
	for(i=1;i<=10;i++)
	{
		pid = fork();
		if(pid != 0)
		{
			printf("PID:%d parent process continue.\n",getpid());
		}
		else
		{
			printf("PID:%d child process start.\n",getpid());
			printf("PID:%d child process exit.\n",getpid());
			return 0;
		}
	}
	for(i=0;i<10;i++) wait(NULL);
	printf("PID:%d parent process exit.\n",getpid());
	return 0;
}


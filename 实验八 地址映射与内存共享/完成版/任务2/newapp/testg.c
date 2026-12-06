#define __LIBRARY__
#include <unistd.h>
#include <stdio.h>

/* Linux 0.11虚拟机中的旧头文件也可以直接编译此程序。 */
#ifndef __NR_testg
#define __NR_testg 87
#endif
_syscall0(int, testg)

int main(void)
{
    if (testg() < 0) {
        perror("testg");
        return 1;
    }
    printf("testg returned.\n");
    return 0;
}

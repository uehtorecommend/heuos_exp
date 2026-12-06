#define __LIBRARY__
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

extern unsigned int sleep(unsigned int seconds);

#define USE_SHMDT 1
#define BUFFER_SIZE 10
#define NUM 25
#define MAX_CONSUMERS 8
#define DEFAULT_CONSUMERS 3
#define SHM_KEY 5
#define STOP_VALUE (-1)

#define __NR_sem_open 87
#define __NR_sem_wait 88
#define __NR_sem_post 89
#define __NR_sem_unlink 90
#define __NR_shmget 91
#define __NR_shmat 92
#define __NR_shmdt 93
typedef void sem_t;
_syscall2(int, sem_open, const char *, name, unsigned int, value)
_syscall1(int, sem_wait, sem_t *, sem)
_syscall1(int, sem_post, sem_t *, sem)
_syscall1(int, sem_unlink, const char *, name)
_syscall2(int, shmget, int, key, int, size)
_syscall2(int, shmat, int, shmid, const void *, addr)
#if USE_SHMDT
_syscall2(int, shmdt, int, key, const void *, addr)
#endif

/* 所有消费者共用read_pos，并由mutex保护读出和游标更新。 */
typedef struct {
    int buffer[BUFFER_SIZE];
    int write_pos;
    int read_pos;
    int produced;
    int consumed;
    int checksum;
    int by_consumer[MAX_CONSUMERS];
    int abort_run;
} shared_buffer;

static sem_t *empty, *full, *mutex, *ready, *start;
static const char *names[] = {"d_empty", "d_full", "d_mutex",
                             "d_ready", "d_start"};

static shared_buffer *attach_buffer(void)
{
    int id;
    int address;
    id = shmget(SHM_KEY, 4096);
    if (id < 0) return NULL;
    address = shmat(id, NULL);
    if (address <= 0) return NULL;
    return (shared_buffer *)address;
}

static void push(shared_buffer *s, int value)
{
    int slot;
    sem_wait(empty);
    sem_wait(mutex);
    slot = s->write_pos;
    s->buffer[slot] = value;
    s->write_pos = (slot + 1) % BUFFER_SIZE;
    if (value != STOP_VALUE) {
        s->produced++;
        printf("PRODUCE pid=%d value=%d slot=%d\n", getpid(), value, slot);
        fflush(stdout);
    }
    sem_post(mutex);
    sem_post(full);
}

static int child_work(int role, int consumers)
{
    shared_buffer *s;
    int i, value, slot, result;
    s = attach_buffer();
    sem_post(ready);
    if (!s) {
        perror("child attach");
        return 1;
    }
    sem_wait(start);
    result = 0;
    if (s->abort_run) {
        result = 1;
    } else if (role == 0) {
        for (i = 0; i < NUM; i++) {
            push(s, i);
            sleep(1);
        }
        /* 每个消费者各取一个结束标记，不计入产品数量。 */
        for (i = 0; i < consumers; i++) push(s, STOP_VALUE);
    } else {
        for (;;) {
            sem_wait(full);
            sem_wait(mutex);
            slot = s->read_pos;
            value = s->buffer[slot];
            s->read_pos = (slot + 1) % BUFFER_SIZE;
            if (value != STOP_VALUE) {
                s->consumed++;
                s->checksum += value;
                s->by_consumer[role - 1]++;
                printf("CONSUME worker=%d pid=%d value=%d slot=%d\n",
                       role, getpid(), value, slot);
                fflush(stdout);
            }
            sem_post(mutex);
            sem_post(empty);
            if (value == STOP_VALUE) break;
            sleep(1);
        }
    }
#if USE_SHMDT
    /* 每个子进程退出前先移除自己的映射。 */
    if (shmdt(SHM_KEY, s) < 0) {
        perror("child shmdt");
        result = 1;
    } else {
        printf("DETACH role=%d pid=%d ok\n", role, getpid());
        fflush(stdout);
    }
#endif
    return result;
}

int main(int argc, char **argv)
{
    int consumers, created, i, pid, status, failed, total;
    int handles[5];
    pid_t children[MAX_CONSUMERS + 1];
    shared_buffer *s;
    consumers = argc > 1 ? atoi(argv[1]) : DEFAULT_CONSUMERS;
    if (consumers < 1 || consumers > MAX_CONSUMERS) {
        printf("Usage: %s [consumers:1..8]\n", argv[0]);
        return 1;
    }
    for (i = 0; i < 5; i++) {
        handles[i] = sem_open(names[i], i == 0 ? BUFFER_SIZE : (i == 2 ? 1 : 0));
        if (handles[i] <= 0) {
            perror("sem_open");
            while (i-- > 0) sem_unlink(names[i]);
            return 1;
        }
    }
    empty = (sem_t *)handles[0]; full = (sem_t *)handles[1];
    mutex = (sem_t *)handles[2]; ready = (sem_t *)handles[3];
    start = (sem_t *)handles[4];
    printf("START consumers=%d products=%d detach=%d\n", consumers, NUM, USE_SHMDT);
    fflush(stdout);

    /* 所有fork均在shmat之前进行，避免共享页被fork改成写时复制页面。 */
    created = 0;
    for (i = 0; i <= consumers; i++) {
        pid = fork();
        if (pid == 0) exit(child_work(i, consumers));
        if (pid < 0) { perror("fork"); break; }
        children[created++] = pid;
    }
    s = attach_buffer();
    if (!s) { perror("parent attach"); return 1; }
    memset(s, 0, sizeof(*s));
    s->abort_run = created != consumers + 1;
    for (i = 0; i < created; i++) sem_wait(ready);
    /* 所有映射已建立、共享结构已初始化，再统一开始生产消费。 */
    for (i = 0; i < created; i++) sem_post(start);
    failed = s->abort_run;
    for (i = 0; i < created; i++) {
        if (waitpid(children[i], &status, 0) != children[i] || status != 0) failed = 1;
    }
    total = 0;
    for (i = 0; i < consumers; i++) {
        printf("WORKER id=%d count=%d\n", i + 1, s->by_consumer[i]);
        total += s->by_consumer[i];
    }
    if (s->produced != NUM || s->consumed != NUM || total != NUM ||
        s->checksum != NUM * (NUM - 1) / 2) failed = 1;
    printf("RESULT produced=%d consumed=%d checksum=%d reaped=%d %s\n",
           s->produced, s->consumed, s->checksum, created, failed ? "FAIL" : "PASS");
    fflush(stdout);
#if USE_SHMDT
    /* 父进程持有最后一个映射，统计完成后关闭并释放共享页。 */
    if (shmdt(SHM_KEY, s) < 0) { perror("parent shmdt"); failed = 1; }
    else { printf("DETACH role=parent pid=%d ok\n", getpid()); fflush(stdout); }
#endif
    for (i = 0; i < 5; i++) sem_unlink(names[i]);
    return failed ? 1 : 0;
}

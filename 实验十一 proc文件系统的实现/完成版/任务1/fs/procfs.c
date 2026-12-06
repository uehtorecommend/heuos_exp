#include <stdarg.h>
#include <errno.h>
#include <asm/segment.h>
#include <linux/sched.h>

extern int vsprintf(char *buf, const char *fmt, va_list args);
extern void get_meminfo(int *pages, int *free_pages);

static char psbuffer[4096];
static int ps_len;

static char membuffer[160];
static int mem_len;

static void append_text(char *text, int *len, const char *fmt, ...)
{
    va_list args;
    int written;

    va_start(args, fmt);
    written = vsprintf(text + *len, fmt, args);
    va_end(args);

    *len += written;
}

static int read_text(const char *text, int len, char *buf,
                     int count, off_t *pos)
{
    int n, i;

    if (*pos < 0 || count < 0)
        return -EINVAL;
    if (*pos >= len || count == 0)
        return 0;

    n = len - *pos;
    if (n > count)
        n = count;

    for (i = 0; i < n; i++)
        put_fs_byte(text[*pos + i], buf + i);

    *pos += n;
    return n;
}

static void build_psinfo(void)
{
    struct task_struct *p;
    int i;

    ps_len = 0;
    append_text(psbuffer, &ps_len,
                "pid\tstate\tfather\tcounter\tstart_time\n");

    for (i = 0; i < NR_TASKS; i++) {
        p = task[i];
        if (p)
            append_text(psbuffer, &ps_len, "%ld\t%ld\t%ld\t%ld\t%ld\n",
                        p->pid, p->state, p->father,
                        p->counter, p->start_time);
    }
}

static void build_meminfo(void)
{
    int pages, free_pages;

    get_meminfo(&pages, &free_pages);

    mem_len = 0;
    append_text(membuffer, &mem_len, "Page Count : %d\n", pages);
    append_text(membuffer, &mem_len, "Memory Count : %d Byte\n", pages * 4096);
    append_text(membuffer, &mem_len, "Free Page Count : %d\n", free_pages);
    append_text(membuffer, &mem_len, "Used Page Count : %d\n", pages - free_pages);
}

int psread(int dev, char *buf, int count, off_t *f_pos)
{
    switch (dev) {
    case 0:
        if (*f_pos == 0)
            build_psinfo();
        return read_text(psbuffer, ps_len, buf, count, f_pos);

    case 1:
        if (*f_pos == 0)
            build_meminfo();
        return read_text(membuffer, mem_len, buf, count, f_pos);

    default:
        return -EINVAL;
    }
}

#include <unistd.h>
#include <fcntl.h>
#include <cstdio>
#include <semaphore.h>
#include <pthread.h>
#include <string.h>


int access(const char *path, int mode)
{
    int ret = 0;
    if (memcmp(path, "/log/BSW/EthTcpdump", 19) == 0)
    {
        static int tcpdump_count = 0;
        ret = ((tcpdump_count < 2) ? -1 : 0);
        tcpdump_count += 1;
    }
    else if (memcmp(path, "/proc/boot/EthMonitor.sh", 24) == 0)
    {
        static int monitor_count = 0;
        ret = ((monitor_count == 0) ? 0 : -1);
        monitor_count += 1;   
    }
    else
    {
        static int count = 0;
        ret = ((count == 0) ? -1 : 0);
        count += 1;
    }

    return ret;
}

int open(const char *Filename, int OpenFlag, ...)
{
    int ret = 0;
    if (memcmp(Filename, "/sock4/dev/bpf", 14) == 0)
    {
        static int count = 0;
        ret = ((count < 9) ? -1 : 0);
        count += 1;
    }
    return ret;
}

int close(int fd)
{
    return 0;
}

int usleep(useconds_t usec)
{
    return 0;
}

int fseek(FILE *stream, long int offset, int whence)
{
    static int count = 0;
    int ret = ((count % 24 == 0) ? 1 : 0);
    count += 1;
    return ret;
}

long ftell(FILE *stream)
{
    static int count = 0;
    long ret = ((count % 2 == 0) ? 1310720 : 12345);
    count += 1;
    return ret;
}

int sem_init(sem_t *sem, int pshared, unsigned int value)
{
    return 0;
}

int sem_post(sem_t *sem)
{
    return 0;
}

int sem_wait(sem_t *sem)
{
    return 0;
}



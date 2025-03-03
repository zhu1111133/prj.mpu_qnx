#include <pthread.h>

int pthread_detach(pthread_t thread)
{
    return 0;
}

int pthread_create(pthread_t * thread, const pthread_attr_t * attr, void *(*start_routine)(void *), void * arg)
{
    static int count = 0;
    int ret = ((count % 2 == 0) ? 0 : 1);
    count += 1;
    return ret;
}

int pthread_setname_np(pthread_t thread, const char *name)
{
    static int count = 0;
    int ret = ((count % 2 == 0) ? 0 : 1);
    count += 1;
    return ret;
}
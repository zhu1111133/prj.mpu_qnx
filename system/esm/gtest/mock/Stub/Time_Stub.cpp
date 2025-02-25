#include <time.h>

int timer_create(clockid_t clock_id, struct sigevent * evp, timer_t * timerid)
{
    static int count = 0;
    int ret = ((count == 0) ? 1 : 0);
    count += 1;
    return ret;
}

int timer_settime(timer_t timerid, int flags, const struct itimerspec * value, struct itimerspec * ovalue)
{
    static int count = 0;
    int ret = ((count == 0) ? 1 : 0);
    count += 1;
    return ret;
}
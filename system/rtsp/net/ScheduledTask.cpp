#include "ScheduledTask.h"



timeval timeval_plus(const timeval& old_val,uint32_t ms)
{
    timeval new_val;
    new_val.tv_sec = old_val.tv_sec + ms / 1000;            // sec
    new_val.tv_usec = old_val.tv_usec + (ms % 1000) * 1000; // microsec

    if (new_val.tv_usec >= MILLION)
    {
        new_val.tv_sec += new_val.tv_usec / MILLION;
        new_val.tv_usec %= MILLION;
    }
    return new_val;
}


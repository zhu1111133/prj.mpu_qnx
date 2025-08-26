#pragma once

#include <time.h>

class ClockTimer
{
public:
    inline void start()
    {
        clock_gettime(CLOCK_REALTIME, &begin_);
    }

    inline void stop()
    {
        clock_gettime(CLOCK_REALTIME, &end_);
    }

    inline timespec time()
    {
        return ClockTimer::Diff(begin_, end_);
    }

    double timeInUs()
    {
        long seconds     = end_.tv_sec - begin_.tv_sec;
        long nanoseconds = end_.tv_nsec - begin_.tv_nsec;
        double elapsed   = static_cast<double>(seconds) * 1e6 + static_cast<double>(nanoseconds) * 1e-3;
        return elapsed;
    }

    double timeInNs()
    {
        long seconds     = end_.tv_sec - begin_.tv_sec;
        long nanoseconds = end_.tv_nsec - begin_.tv_nsec;
        double elapsed   = static_cast<double>(seconds) * 1e9 + static_cast<double>(nanoseconds);
        return elapsed;
    }

    double timeInS()
    {
        return (timeInNs() * 1e-9);
    }

    static inline timespec Diff(const timespec& begin, const timespec& end)
    {
        timespec ret;
        ret.tv_sec  = end.tv_sec - begin.tv_sec;
        ret.tv_nsec = end.tv_nsec - begin.tv_nsec;
        if (ret.tv_nsec < 0)
        {
            ret.tv_nsec += 1000000000;
        }
        return ret;
    }

private:
    struct timespec begin_;
    struct timespec end_;
};
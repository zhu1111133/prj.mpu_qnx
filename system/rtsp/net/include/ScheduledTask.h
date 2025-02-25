#pragma once
#include <sys/time.h>
#include <stdint.h>

#include "Event.h"

#define MILLION (1000000)
struct timeval timeval_plus(const timeval& old_val,uint32_t ms);

class ScheduledTask
{
public:
    typedef uint32_t TimeInterval; // 单位 ms 
    ScheduledTask(TimerEvent *event, TimeInterval val)
        : mTimerEvent(event), mTimeInterval(val)
    {
    }
    ~ScheduledTask() {}
    bool operator>(const ScheduledTask &other) const
    {
        if (mTriggerTime.tv_sec != other.mTriggerTime.tv_sec)
        {
            return mTriggerTime.tv_sec > other.mTriggerTime.tv_sec;
        }
        return mTriggerTime.tv_usec > other.mTriggerTime.tv_usec;
    }
    friend class DelayQueue;
private:
    TimerEvent *mTimerEvent;
    struct timeval mTriggerTime;
    TimeInterval mTimeInterval;
};


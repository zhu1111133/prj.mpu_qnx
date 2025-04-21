#pragma once
#include <sys/time.h>
#include <stdint.h>

#include "Event.h"

#define MILLION (1000000)
struct timeval timeval_plus(const timeval& old_val, uint32_t ms);
uint64_t generateTaskToken();

using TaskToken = uint64_t;

class ScheduledTask
{
public:
    typedef uint32_t TimeInterval; // unit ms
    ScheduledTask() = default;
    ScheduledTask(TimerEvent* event, TimeInterval val);
    TaskToken getTaskToken() const;
    ~ScheduledTask();
    bool operator>(const ScheduledTask& other) const;
    inline void setOnceFlag(bool once){mIsOnce = once;}
    inline bool isOnce(){return mIsOnce;}
    friend class DelayQueue;

private:
    TimerEvent*    mTimerEvent;
    struct timeval mTriggerTime;
    TimeInterval   mTimeInterval;
    TaskToken      mTaskToken;
    bool           mIsOnce = false;
};

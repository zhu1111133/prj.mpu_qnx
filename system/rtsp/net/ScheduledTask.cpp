#include <atomic>
#include "ScheduledTask.h"

ScheduledTask::ScheduledTask(TimerEvent *event, TimeInterval val)
    : mTimerEvent(event), mTimeInterval(val), mTaskToken(generateTaskToken())
{
}
TaskToken ScheduledTask::getTaskToken() const
{
    return mTaskToken;
}
ScheduledTask::~ScheduledTask()
{
}

bool ScheduledTask::operator>(const ScheduledTask &other) const
{
    if (mTriggerTime.tv_sec != other.mTriggerTime.tv_sec)
    {
        return mTriggerTime.tv_sec > other.mTriggerTime.tv_sec;
    }
    return mTriggerTime.tv_usec > other.mTriggerTime.tv_usec;
}

timeval timeval_plus(const timeval &old_val, uint32_t ms)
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

uint64_t generateTaskToken() {
    static std::atomic<uint64_t> counter(0); 
    return ++counter; 
}
#include "DelayQueue.h"
#include <ctime> 

DelayQueue::DelayQueue()
{
}

DelayQueue *DelayQueue::createNew()
{
    return new DelayQueue();
}

void timespec_to_timeval(const struct timespec &ts, struct timeval &tv) {
    tv.tv_sec = ts.tv_sec;
    tv.tv_usec = ts.tv_nsec / 1000; // ns ->millisec
}

void get_current_time(struct timeval &tv) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts); 
    timespec_to_timeval(ts, tv);
}

void DelayQueue::addTask(ScheduledTask &task)
{
    struct timeval now;
    get_current_time(now);
    auto delayMs = task.mTimeInterval;
    task.mTriggerTime.tv_sec = now.tv_sec + delayMs / 1000;            // sec
    task.mTriggerTime.tv_usec = now.tv_usec + (delayMs % 1000) * 1000; // millisec

    if (task.mTriggerTime.tv_usec >= 1000000)
    {
        task.mTriggerTime.tv_sec += task.mTriggerTime.tv_usec / 1000000;
        task.mTriggerTime.tv_usec %= 1000000;
    }
    mTasks.push(task);
    mTaskMap[task.getTaskToken()] = task;
}

bool DelayQueue::removeTask(TaskToken token)
{
    auto it = mTaskMap.find(token);
    if (it == mTaskMap.end())
    {
        return false;
    }
    mTaskMap.erase(it);
    return true;
}

struct timeval DelayQueue::timeToNextAlarm()
{
    struct timeval timeout = {0, 0};
    if (mTasks.empty())
    {
        timeout.tv_sec = -1; // queue is empty
        return timeout;
    }
    struct timeval now;
    get_current_time(now);
    struct timeval nextTrigger = mTasks.top().mTriggerTime;

    if (timercmp(&now, &nextTrigger, >=))
    {
        timeout.tv_sec = 0;
        timeout.tv_usec = 0;
    }
    else
    {
        timersub(&nextTrigger, &now, &timeout); // timeout = nextTrigger - now
    }
    return timeout;
}

// check next task 
bool DelayQueue::checkTask(const ScheduledTask &task)
{
    if (mTaskMap.find(task.getTaskToken()) != mTaskMap.end())
    {
        return true;
    }
    return false;
}

void DelayQueue::handleAlarm()
{
    struct timeval now;
    get_current_time(now);
    while (!mTasks.empty())
    {
        auto task = mTasks.top(); 
        bool isValid = checkTask(task);
        if (!isValid)
        {
            mTasks.pop();
            continue;
        }
        if (timercmp(&now, &task.mTriggerTime, <))
        {
            break;
        }
        if (task.mTimerEvent)
        {
            task.mTimerEvent->handleTimeout();
        }
        task.mTriggerTime.tv_sec += task.mTimeInterval / 1000;           
        task.mTriggerTime.tv_usec += (task.mTimeInterval % 1000) * 1000;

        if (task.mTriggerTime.tv_usec >= 1000000)
        {
            task.mTriggerTime.tv_sec += task.mTriggerTime.tv_usec / 1000000;
            task.mTriggerTime.tv_usec %= 1000000;
        }
        mTasks.pop();
        if (!task.isOnce()){
            mTasks.push(task);
        }
    }
}



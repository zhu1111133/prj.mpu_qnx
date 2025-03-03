#include "DelayQueue.h"


DelayQueue::DelayQueue()
{

}

DelayQueue * DelayQueue::createNew()
{
    return new DelayQueue();
}

void DelayQueue::addTimerTask(ScheduledTask &task)
{
    struct timeval now, triggerTime;
    gettimeofday(&now, nullptr);
    auto delayMs = task.mTimeInterval;
    task.mTriggerTime.tv_sec = now.tv_sec + delayMs / 1000;            // 秒
    task.mTriggerTime.tv_usec = now.tv_usec + (delayMs % 1000) * 1000; // 微秒

    // 处理微秒进位
    if (task.mTriggerTime.tv_usec >= 1000000)
    {
        task.mTriggerTime.tv_sec += task.mTriggerTime.tv_usec / 1000000;
        task.mTriggerTime.tv_usec %= 1000000;
    }
    mTasks.push(task);
}

struct timeval DelayQueue::timeToNextAlarm()
{
    struct timeval timeout = {0, 0};
    if (mTasks.empty())
    {
        timeout.tv_sec = -1; // 队列为空，表示无需等待
        return timeout;
    }
    struct timeval now;
    gettimeofday(&now, nullptr);
    struct timeval nextTrigger = mTasks.top().mTriggerTime;

    // 计算时间差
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

void DelayQueue::handleAlarm()
{
    struct timeval now;
    gettimeofday(&now, nullptr);
    while (!mTasks.empty())
    {
        ScheduledTask task = mTasks.top(); // 获取队列顶部任务
        if (timercmp(&now, &task.mTriggerTime, <))
        {
            break;
        }
        if (task.mTimerEvent)
        {
            task.mTimerEvent->handleEvent();
        }
        task.mTriggerTime.tv_sec += task.mTimeInterval / 1000;            // 周期增加秒
        task.mTriggerTime.tv_usec += (task.mTimeInterval % 1000) * 1000; // 周期增加微秒

        // 处理微秒进位
        if (task.mTriggerTime.tv_usec >= 1000000)
        {
            task.mTriggerTime.tv_sec += task.mTriggerTime.tv_usec / 1000000;
            task.mTriggerTime.tv_usec %= 1000000;
        }
        mTasks.pop(); // 移除旧任务
        mTasks.push(task);
    }
}
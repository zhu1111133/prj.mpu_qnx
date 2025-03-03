#pragma once

#include <sys/time.h>
#include <queue>
#include "ScheduledTask.h"


class DelayQueue
{
public:
    static DelayQueue *createNew();
    DelayQueue();
    void addTimerTask(ScheduledTask &task);
    struct timeval timeToNextAlarm();
    void handleAlarm();
private:
    std::priority_queue<ScheduledTask, std::vector<ScheduledTask>, std::greater<>> mTasks;
};
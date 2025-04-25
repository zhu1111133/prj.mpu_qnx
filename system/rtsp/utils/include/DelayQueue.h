#pragma once

#include <sys/time.h>
#include <queue>
#include <unordered_map>
#include "ScheduledTask.h"

class DelayQueue
{
public:
    static DelayQueue* createNew();
    DelayQueue();
    void           addTask(ScheduledTask& task);
    bool           removeTask(TaskToken token);
    struct timeval timeToNextAlarm();
    void           handleAlarm();
    
private:
    std::priority_queue<ScheduledTask, std::vector<ScheduledTask>, std::greater<>> mTasks;
    std::unordered_map<TaskToken, ScheduledTask> mTaskMap;
    bool checkTask(const ScheduledTask &task);
};

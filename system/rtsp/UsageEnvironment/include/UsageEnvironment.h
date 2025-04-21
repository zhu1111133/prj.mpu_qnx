#pragma once
#include "EventScheduler.h"
#include "ThreadPool.h"

class UsageEnvironment
{
public:
    static UsageEnvironment* createNew(EventScheduler* scheduler, ThreadPool* threadPool);

    UsageEnvironment(EventScheduler* scheduler, ThreadPool* threadPool);
    ~UsageEnvironment();

    EventScheduler* scheduler();
    ThreadPool*     threadPool();

private:
    EventScheduler* mScheduler;
    ThreadPool*     mThreadPool;
};

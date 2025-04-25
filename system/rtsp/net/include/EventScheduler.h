#pragma once
#include <vector>
#include <queue>

#include <mutex>
#include "Event.h"
#include "ScheduledTask.h"
#include "SelectPoller.h"
#include "ScheduledTask.h"

class EventScheduler
{
public:
    typedef void (*Callback)(void*);

    static EventScheduler* createNew();

    EventScheduler();
    virtual ~EventScheduler();

    bool addTriggerEvent(TriggerEvent* event);
    TaskToken addScheduleTask(TimerEvent* event, ScheduledTask::TimeInterval interval);
    bool removeScheduleTask(TaskToken taskId);
    bool addIOEvent(IOEvent* event);
    bool updateIOEvent(IOEvent* event);
    bool removeIOEvent(IOEvent* event);

    void loop();

private:
    void handleTriggerEvents();

private:
    bool                       mQuit;
    SelectPoller*              mPoller;
    DelayQueue*                mDelayQueue;
    std::vector<TriggerEvent*> mTriggerEvents;

    std::queue<std::pair<Callback, void*>> mCallBackQueue;
    std::mutex                             mMutex;
};

#pragma once
#include <vector>
#include <queue>

#include "Mutex.h"
#include "Event.h"
#include "ScheduledTask.h"
#include "SelectPoller.h"

class EventScheduler
{
public:
    typedef void (*Callback)(void*);

    static EventScheduler* createNew();

    EventScheduler();
    virtual ~EventScheduler();

    bool addTriggerEvent(TriggerEvent* event);
    void addTimedEventRunEvery(TimerEvent* event, ScheduledTask::TimeInterval interval);
    bool removeTimedEvent(uint32_t timerId);
    bool addIOEvent(IOEvent* event);
    bool updateIOEvent(IOEvent* event);
    bool removeIOEvent(IOEvent* event);

    void loop();

    void runInLocalThread(Callback callBack, void* arg);
    void handleOtherEvent();

private:
    void handleTriggerEvents();

private:
    bool mQuit;
    SelectPoller* mPoller;
    DelayQueue *mDelayQueue;
    std::vector<TriggerEvent*> mTriggerEvents;

    std::queue<std::pair<Callback, void*> > mCallBackQueue;
    Mutex* mMutex;
};
#include <sys/eventfd.h>
#include <unistd.h>
#include <stdint.h>
#include <signal.h>
#include <stdio.h>

#include "EventScheduler.h"
#include "SelectPoller.h"


EventScheduler* EventScheduler::createNew()
{
    return new EventScheduler();
}

EventScheduler::EventScheduler()
    : mQuit(false)
{
    mPoller = SelectPoller::createNew();
    mMutex = Mutex::createNew();
    mDelayQueue = DelayQueue::createNew();
}

EventScheduler::~EventScheduler()
{
    delete mDelayQueue;
    delete mPoller;
    delete mMutex;
}

bool EventScheduler::addTriggerEvent(TriggerEvent* event)
{
    mTriggerEvents.push_back(event);
    printf ("EventScheduler::addTriggerEvent \n");
    return true;
}

void EventScheduler::addTimedEventRunEvery(TimerEvent* event, ScheduledTask::TimeInterval interval)
{
    ScheduledTask task{event,interval};
    mDelayQueue->addTimerTask(task);
}

bool EventScheduler::removeTimedEvent(uint32_t timerId)
{
    printf ("EventScheduler::removeTimedEvent %d\n",timerId);
    return true;
    // return mTimerManager->removeTimer(timerId);
}

bool EventScheduler::addIOEvent(IOEvent* event)
{
    return mPoller->addIOEvent(event);
}

bool EventScheduler::updateIOEvent(IOEvent* event)
{
    return mPoller->updateIOEvent(event);
}

bool EventScheduler::removeIOEvent(IOEvent* event)
{
    return mPoller->removeIOEvent(event);
}

void EventScheduler::loop()
{
    while(mQuit != true)
    {
        this->handleTriggerEvents();
        mPoller->handleEvent(*mDelayQueue);
        this->handleOtherEvent();
    }
}

void EventScheduler::handleTriggerEvents()
{
    if(!mTriggerEvents.empty())
    {
        for(std::vector<TriggerEvent*>::iterator it = mTriggerEvents.begin();
            it != mTriggerEvents.end(); ++it)
        {
            (*it)->handleEvent();
            printf ("%s %p\n",__func__);
        }

        mTriggerEvents.clear();
    }
}

void EventScheduler::runInLocalThread(Callback callBack, void* arg)
{
    MutexLockGuard mutexLockGuard(mMutex);
    mCallBackQueue.push(std::make_pair(callBack, arg));
}

void EventScheduler::handleOtherEvent()
{
    // printf ("%s \n",__func__);
    MutexLockGuard mutexLockGuard(mMutex);
    while(!mCallBackQueue.empty())
    {
        std::pair<Callback, void*> event = mCallBackQueue.front();
        event.first(event.second);
    }
}
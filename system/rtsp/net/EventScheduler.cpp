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
    mPoller     = SelectPoller::createNew();
    mDelayQueue = DelayQueue::createNew();
}

EventScheduler::~EventScheduler()
{
    delete mDelayQueue;
    delete mPoller;
}

bool EventScheduler::addTriggerEvent(TriggerEvent* event)
{
    LOG_DEBUG("EventScheduler::addTriggerEvent ");
    mTriggerEvents.push_back(event);
    return true;
}

TaskToken EventScheduler::addScheduleTask(TimerEvent* event, ScheduledTask::TimeInterval interval)
{
    LOG_DEBUG("EventScheduler::addScheduleTask ");
    ScheduledTask task{event, interval};
    mDelayQueue->addTask(task);
    return task.getTaskToken();
}

bool EventScheduler::removeScheduleTask(TaskToken taskId)
{
    LOG_DEBUG("EventScheduler::removeScheduleTask %d", taskId);
    return mDelayQueue->removeTask(taskId);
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
    while (mQuit != true)
    {
        this->handleTriggerEvents();
        mPoller->handleEvent(*mDelayQueue);
    }
}

void EventScheduler::handleTriggerEvents()
{
    if (!mTriggerEvents.empty())
    {
        for (TriggerEvent* event : mTriggerEvents)
        {
            event->handleEvent();
        }

        mTriggerEvents.clear();
    }
}

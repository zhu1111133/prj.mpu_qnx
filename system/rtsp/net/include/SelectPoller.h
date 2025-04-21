#pragma once
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <map>
#include <vector>

#include "Event.h"
#include "DelayQueue.h"

class Poller
{
public:
    virtual ~Poller()
    {
    }

    virtual bool addIOEvent(IOEvent* event)    = 0;
    virtual bool updateIOEvent(IOEvent* event) = 0;
    virtual bool removeIOEvent(IOEvent* event) = 0;

protected:
    Poller()
    {
    }

protected:
    typedef std::map<int, IOEvent*> IOEventMap;
    IOEventMap                      mEventMap;
};

class SelectPoller : public Poller
{
public:
    static SelectPoller* createNew();

    SelectPoller();
    virtual ~SelectPoller();
    virtual bool addIOEvent(IOEvent* event);
    virtual bool updateIOEvent(IOEvent* event);
    virtual bool removeIOEvent(IOEvent* event);
    void         handleEvent(DelayQueue& queue);

private:
    fd_set                mReadSet;
    fd_set                mWriteSet;
    fd_set                mExceptionSet;
    int                   mMaxNumSockets;
    std::vector<IOEvent*> mEvents;
};

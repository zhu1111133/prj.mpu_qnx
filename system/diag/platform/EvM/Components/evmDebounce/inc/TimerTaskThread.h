#ifndef TIMER_TASK_THREAD_H
#define TIMER_TASK_THREAD_H

#include <cstdint>
#include <iostream>
#include <functional>
#include <map>
#include <thread>
#include <semaphore.h>
#include <mutex>
#include <vector>
#include <tuple>

namespace Diag
{
namespace EvM
{

// * trgger action for TimerTask
// * void Action(EVNET_STATUS status)
using TimerTaskTriggerAction = std::function<void()>;
class TimerTask
{
public:
    TimerTask()
    :mStart{std::chrono::steady_clock::now()}
    ,mInterval{0}
    ,mAction{nullptr}
    {

    };

    TimerTask(uint32_t interval, TimerTaskTriggerAction action) /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
    :mStart{std::chrono::steady_clock::now()}
    ,mInterval{interval}
    ,mAction{std::move(action)}
    {
    };

    TimerTask(const TimerTask& rhs)
    {
        mStart = rhs.mStart;
        mInterval = rhs.mInterval;
        mAction = rhs.mAction;
    };

    TimerTask& operator=(const TimerTask& rhs) &
    {
        if (this != &rhs)
        {
            mStart = rhs.mStart;
            mInterval = rhs.mInterval;
            mAction = rhs.mAction;
        }
        return *this;
    };

    ~TimerTask() = default;

    bool checkAndTrigger() const;
private:
    // * create time of TimerTask
    std::chrono::time_point<std::chrono::steady_clock> mStart;
    // * trigger interval after create TimerTask
    uint32_t mInterval;
    // * trigger action of TimerTask
    TimerTaskTriggerAction mAction;
};

// * map to store TimerTask
using TimerTaskList = std::map<int32_t, TimerTask>;
// <evtId, TimerTask>
using VTimerTask = std::vector<std::tuple<uint16_t, TimerTask>>;

class TimerTaskThread
{
public:
    static TimerTaskThread& getInstance();
    bool addTask(uint16_t eventId, const TimerTask& task);
    bool addTasks(VTimerTask& vTasks);
    void deleteTask(uint16_t eventId);
    void stop();
    void start();
    void join() const;
private:
    TimerTaskThread();
    void run();
    std::unique_ptr<std::thread> mpThread;
    sem_t mSem;
    std::mutex mMtx;
    TimerTaskList mMpTimerTask;
    volatile bool mDoloop;
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif    // TIMER_TASK_THREAD_H

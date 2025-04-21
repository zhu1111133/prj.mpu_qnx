#include "TimerTaskThread.h"

using Diag::EvM::TimerTask;
using Diag::EvM::TimerTaskThread;

bool TimerTask::checkAndTrigger() const
{
    const auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - mStart);
    const uint32_t interval = static_cast<uint32_t>(diff.count());
    if(interval >= mInterval)
    {
        if(mAction)
        {
            mAction();
            return true;
        }
    }
    return false;
}

TimerTaskThread& TimerTaskThread::getInstance()
{
    static TimerTaskThread sInstance;
    return sInstance;
}

TimerTaskThread::TimerTaskThread() //PRQA S 4207 ++ #RB_DEVIATION_PJ-W3_qacpp_4207
: mpThread{nullptr}
, mMtx{}
, mMpTimerTask()
{
    mMpTimerTask.clear();
    std::ignore = sem_init(&mSem, 0, 0);
    mDoloop = true;
}

void TimerTaskThread::start()
{
    if( nullptr != mpThread)
    {
        return;
    }

    auto Runable = [this](){        /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
        std::ignore = pthread_setname_np(pthread_self(), "debounce4Timer");
        this->run();
    };

    mpThread = std::make_unique<std::thread>(Runable);
}

void TimerTaskThread::stop()
{
    if((nullptr != mpThread) && mDoloop)
    {
        mDoloop  = false;
        std::ignore = sem_post(&mSem);
    }
}

void TimerTaskThread::join() const
{
    if(nullptr != mpThread)
    {
        mpThread->join();
    }
}

bool TimerTaskThread::addTask(uint16_t eventId, const TimerTask& task)
{
    {
        const std::unique_lock<std::mutex> lock(mMtx);
        mMpTimerTask[eventId] = task;
    }
    std::ignore = sem_post(&mSem);
    return true;
}


bool TimerTaskThread::addTasks(VTimerTask& vTasks)
{
    uint16_t evtId = 0;
    TimerTask task;
    {
        const std::unique_lock<std::mutex> lock(mMtx);
        for(const auto& _t : vTasks)
        {
            std::tie(evtId, task) = _t;
            mMpTimerTask[evtId] = task;
        }
    }
    std::ignore = sem_post(&mSem);
    return true;
}

void TimerTaskThread::deleteTask(uint16_t eventId)
{
    const std::unique_lock<std::mutex> lock(mMtx);
    std::ignore = mMpTimerTask.erase(eventId);
}

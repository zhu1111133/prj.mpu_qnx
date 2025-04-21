#include "EventTimerStatus.h"

using Diag::EvM::EventTimerStatus;
using Diag::EvM::TimerTaskThread;
using Diag::EvM::EVENT_STATUS;

namespace Diag
{
namespace EvM
{
// UNIT is ms(milliseconds)
static constexpr uint32_t TIMER_EVENT_THREAD_INTERVAL = 10;
}   // end of namespace EvM
}   // end of namespace Diag

void TimerTaskThread::run()
{
    while(mDoloop)
    {
        // * wait for producer to produce task
        std::ignore = sem_wait(&mSem);
        // * loop 1
        // * only start loop1 while taskList is not empty
        while(mDoloop)
        {
            // Acquire lock before accessing mMpTimerTask
            std::unique_lock<std::mutex> lock(mMtx);    /*PRQA S 4117 # RB_DEVIATION_PJ-W3_rcma_4117*/

            if(mMpTimerTask.empty())
            {
                break;  // Release lock automatically when going out of scope
            }

            std::vector<int32_t> keyOfTasksDone;

            // Traverse task list to trigger tasks
            for(auto iter = mMpTimerTask.begin(); iter != mMpTimerTask.end(); ++iter) //PRQA S 4687 #RB_DEVIATION_PJ-W3_qacpp_4687
            {
                if(iter->second.checkAndTrigger())
                {
                    keyOfTasksDone.push_back(iter->first);
                }
            }

            for(const auto key : keyOfTasksDone)
            {
                std::ignore = mMpTimerTask.erase(key);
            }

            // Release lock explicitly (optional, because unique_lock will release automatically here)
            lock.unlock();

            // Sleep to prevent busy-waiting
            std::this_thread::sleep_for(std::chrono::milliseconds(TIMER_EVENT_THREAD_INTERVAL));
        }
    }
}


EventTimerStatus::EventTimerStatus()
:EventStatus{}
,mStatus{EVENT_STATUS::PASSED}
{
}

EVENT_STATUS EventTimerStatus::getStatus()
{
    return mStatus;
}

void EventTimerStatus::setStatus(uint16_t event, EVENT_STATUS status, uint32_t limit, std::function<bool(EVENT_STATUS)> cbk)    /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    if(isStatusMature(status))
    {
        mStatus = status;
        TimerTaskThread::getInstance().deleteTask(event);
        setMatureStatus(status, std::move(cbk));
        return;
    }

    if(mStatus != status)
    {
        mStatus = status;
        const auto taskAction = [this, status, cbk](){        /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
            this->mStatus = (EVENT_STATUS::PREPASSED == status)?EVENT_STATUS::PASSED : EVENT_STATUS::FAILED;
            this->setMatureStatus(this->mStatus, cbk);
        };
        const TimerTask timeTask(limit, taskAction);
        std::ignore = TimerTaskThread::getInstance().addTask(event, timeTask);
    }
}

bool EventTimerStatus::setStatusWithoutDebounce(uint16_t event, EVENT_STATUS status, std::function<bool(EVENT_STATUS)> cbk) /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    if(isStatusMature(status))
    {
        mStatus.store(status);
        TimerTaskThread::getInstance().deleteTask(event);
        setMatureStatus(status, std::move(cbk));
        return false;
    }

    if(mStatus != status)
    {
        mStatus.store(status);
        return true;
    }
    return false;
}

void EventTimerStatus::setStatusWithoutAction(EVENT_STATUS status)
{
    mStatus.store(status);
}

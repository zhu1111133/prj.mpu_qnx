#include "EventCountStatus.h"

using Diag::EvM::EventCountStatus;
using Diag::EvM::EVENT_STATUS;

EventCountStatus::EventCountStatus()
:EventStatus()
,mStatus(EVENT_STATUS::PASSED)
,mCount(1u)
{
}

EVENT_STATUS EventCountStatus::getStatus()
{
    return mStatus.load();
}

void EventCountStatus::setStatus(uint16_t event, EVENT_STATUS status, uint32_t limit, std::function<bool(EVENT_STATUS)> cbk)    /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    static_cast<void>(event);
    if(isStatusMature(status))
    {
        mStatus.store(status);
        setMatureStatus(status, cbk);
        return;
    }

    if(mStatus.load() == status)
    {
        mCount++;
    }
    else
    {
        mStatus.store(status);
        mCount = 1u;
    }

    if(mCount >= limit)
    {
        mStatus.store((EVENT_STATUS::PREPASSED == status)?EVENT_STATUS::PASSED : EVENT_STATUS::FAILED);
        setMatureStatus(mStatus.load(), std::move(cbk));
    }
}

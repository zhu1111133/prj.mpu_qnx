#include "EventStatus.h"
#include "DiagLog.h"

using Diag::EvM::EVENT_STATUS;
using Diag::EvM::EventStatus;


bool Diag::EvM::isStatusMature(EVENT_STATUS status)
{
    return (EVENT_STATUS::PASSED == status) || (EVENT_STATUS::FAILED == status);
}

EventStatus::EventStatus()
: mMatureStatus(EVENT_STATUS::PASSED)
{
    // * log nothing
}

void EventStatus::setMatureStatus(EVENT_STATUS status, std::function<bool(EVENT_STATUS)> cbk)   /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    const uint32_t print_status = static_cast<uint32_t>(status);
    if(!isStatusMature(status))
    {
        DIAG_LOG_E << "EventStatus:setMatureStatus -> status: "<< print_status << "is not matured";
        return;
    }

    if(mMatureStatus.load() != status)
    {
        mMatureStatus.store(status);
        // * send event status to mcu
        if(cbk)
        {
            std::ignore = cbk(status);
        }
    }
}


bool EventStatus::setStatusWithoutDebounce(uint16_t event, EVENT_STATUS status, std::function<bool(EVENT_STATUS)> cbk)
{
    std::ignore = event;
    std::ignore = status;
    std::ignore = cbk;
    return false;
}

void EventStatus::setStatusWithoutAction(EVENT_STATUS status)
{
    std::ignore = status;
}

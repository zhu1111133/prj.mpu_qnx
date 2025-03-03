#include "evmDebounce.h"
/* PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qac_3803*/
#include "DiagLog.h"

using Diag::EvM::NotifyMatureEvent;
using Diag::EvM::EVENT_STATUS;
namespace Diag
{
namespace EvM
{
std::unique_ptr<evmDebounce> evmDebounce::instance = nullptr;

// Static method to create an instance
void evmDebounce::createInstance(const std::map<uint16_t, EventSetting>& evtdebouce) {
    if (instance == nullptr) {
        instance = std::make_unique<evmDebounce>(evtdebouce);
    }
}

evmDebounce& evmDebounce::getInstance()
{
    if (instance == nullptr) {
        DIAG_LOG_E << "Instance not created. Call CreateInstance first.";
        throw std::runtime_error("Instance not created. Call createInstance first.");
    }
    return *instance;
}

evmDebounce::evmDebounce(const std::map<uint16_t, EventSetting>& evtdebouce)
: mMatureEventHandler{nullptr}
, mEventList(std::move(evtdebouce))
{
    // debounce thread for timer
    TimerTaskThread::getInstance();
   
}

void evmDebounce::registMatureEventHandler(NotifyMatureEvent observer)  /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    mMatureEventHandler = std::move(observer);
}

NotifyMatureEvent evmDebounce::getMatureEventHandler() const
{
    return mMatureEventHandler;
}

void evmDebounce::setEventStatus(uint16_t evtId, EVENT_STATUS status)
{
    const uint8_t print_status = static_cast<uint8_t>(status);
    const auto iter = mEventList.find(evtId);
    if(EVENT_STATUS::PREFAILED < status)
    {
        DIAG_LOG_E << "setEventStatus:event status is invalid, evt:" << evtId << " status:" << print_status;
        return;
    }

    if(iter != mEventList.end())
    {
        uint32_t prePassMatureCount = 0;
        uint32_t preFailMatureCount = 0;
        EventType evtType = EventType::COUNT;
        std::shared_ptr<EventStatus> pEvtStatus;
        std::tie(prePassMatureCount, preFailMatureCount, evtType, pEvtStatus) = iter->second;

        if(nullptr == pEvtStatus)
        {
            if(EventType::COUNT == evtType)
            {
                iter->second = std::make_tuple( prePassMatureCount, preFailMatureCount, evtType, std::shared_ptr<EventStatus>(new EventCountStatus()));
            }
            else if(EventType::TIMER == evtType)
            {
                iter->second = std::make_tuple( prePassMatureCount, preFailMatureCount, evtType, std::shared_ptr<EventStatus>(new EventTimerStatus()));
            }
            else
            {
                DIAG_LOG_E << "enter eventHandle:event config type is invalid, evt:" << evtId;
                return;
            }
            // * get EventCountStatus after initialize
            pEvtStatus = std::get<3>(iter->second);
        }
        const auto eventMatureHandler = [this, evtId](EVENT_STATUS status)->bool{     /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
            if(this->getMatureEventHandler())
            {
                return this->getMatureEventHandler()(evtId, status);
            }
            return false;
        };

        pEvtStatus->setStatus(evtId, status, (EVENT_STATUS::PREPASSED == status) ? prePassMatureCount : preFailMatureCount, eventMatureHandler);
    }
    else
    {
        DIAG_LOG_E << "No Found evt:" << evtId << "status: "<< print_status;
    }
}

void evmDebounce::setEventStatus(VFaultEvent& v)
{
    VTimerTask timerTasks;
    timerTasks.clear();
    for(const auto& element : v)
    {
        uint16_t evtId = element.m_evtId;
        const EVENT_STATUS status = element.m_status;

        const uint8_t print_status = static_cast<uint8_t>(status);
        const auto iter = mEventList.find(evtId);
        if(EVENT_STATUS::PREFAILED < status)
        {
            DIAG_LOG_E << "setEventStatus:event status is invalid, evt:" << evtId << " status:" << print_status;
            continue;
        }

        if(iter != mEventList.end())
        {
            uint32_t prePassMatureCount = 0;
            uint32_t preFailMatureCount = 0;
            EventType evtType = EventType::COUNT;
            std::shared_ptr<EventStatus> pEvtStatus;
            std::tie(prePassMatureCount, preFailMatureCount, evtType, pEvtStatus) = iter->second;

            if(nullptr == pEvtStatus)
            {
                if(EventType::COUNT == evtType)
                {
                    iter->second = std::make_tuple( prePassMatureCount, preFailMatureCount, evtType, std::shared_ptr<EventStatus>(new EventCountStatus()));
                }
                else if(EventType::TIMER == evtType)
                {
                    iter->second = std::make_tuple( prePassMatureCount, preFailMatureCount, evtType, std::shared_ptr<EventStatus>(new EventTimerStatus()));
                }
                else
                {
                    DIAG_LOG_E << "enter eventHandle:event config type is invalid, evt:" << evtId;
                    continue;
                }
                // * get EventCountStatus after initialize
                pEvtStatus = std::get<3>(iter->second);
            }
            const auto eventMatureHandler = [this, evtId](EVENT_STATUS status)->bool{     /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
                if(this->getMatureEventHandler())
                {
                    return this->getMatureEventHandler()(evtId, status);
                }
                return false;
            };

            if(EventType::COUNT == evtType)
            {
                pEvtStatus->setStatus(evtId, status, (EVENT_STATUS::PREPASSED == status) ? prePassMatureCount : preFailMatureCount, eventMatureHandler);
            }
            else
            {

                if( pEvtStatus->setStatusWithoutDebounce(evtId, status, eventMatureHandler) )
                {
                    const auto taskAction = [pEvtStatus = std::move(pEvtStatus), status, eventMatureHandler](){       /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
                        const EVENT_STATUS tempStatus = (EVENT_STATUS::PREPASSED == status)?EVENT_STATUS::PASSED : EVENT_STATUS::FAILED;
                        pEvtStatus->setStatusWithoutAction(tempStatus);
                        pEvtStatus->setMatureStatus(tempStatus, eventMatureHandler);
                    };
                    TimerTask timeTask((EVENT_STATUS::PREPASSED == status) ? prePassMatureCount : preFailMatureCount, taskAction);
                    timerTasks.push_back(std::make_tuple(evtId, timeTask));
                }
            }
        }
#ifndef UNIT_TEST
        else
        {
            DIAG_LOG_E << "No Found evt:" << evtId << "status: "<< print_status;
        }
#endif
    }

    TimerTaskThread::getInstance().addTasks(timerTasks);
}


EVENT_STATUS evmDebounce::getEventStatus(uint16_t evtId)
{
    EVENT_STATUS evtStatus = EVENT_STATUS::PASSED;
    uint32_t prePassMatureCount = 0;
    uint32_t preFailMatureCount = 0;
    EventType evtType = EventType::COUNT;
    std::shared_ptr<EventStatus> pEvtStatus;
    if(0 != mEventList.count(evtId))
    {
        std::tie(prePassMatureCount, preFailMatureCount, evtType, pEvtStatus) = mEventList[evtId];
    }
    else
    {
        DIAG_LOG_E << "enter eventHandle:getEventStatus, evt:" << evtId << "is not supported";
        evtStatus = EVENT_STATUS::INVALID;
    }

    if(nullptr != pEvtStatus)
    {
        evtStatus = pEvtStatus->getStatus();
    }

    return evtStatus;
}

}   // end of namespace EvM
}   // end of namespace Diag

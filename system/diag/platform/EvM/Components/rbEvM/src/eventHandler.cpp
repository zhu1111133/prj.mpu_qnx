/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */
/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "eventHandler.h"
#include "evmDispacther.h"
#include "DiagUtilities.h"
#include "DiagPowerStateClient.h"
#include "DiagLog.h"

using Diag::EvM::eventHandler;
using Diag::EvM::EVENT_STATUS;

eventHandler *eventHandler::mInstance = nullptr;
static  ara::com::InstanceIdentifier evtHandler("1"); // PRQA S 2300 #RB_DEVIATION_PJ-W3_qacpp_2300
// Static method to create an instance
void eventHandler::createInstance(const std::map<EventID_type, uint16_t>& evtmap) {
    if(nullptr == mInstance)
    {
        mInstance = new eventHandler(evtHandler, evtmap);
    }
    else
    {
        DIAG_LOG_E <<"createInstance unexpect failed !";
    }
}

eventHandler::~eventHandler()
{
    if(nullptr != mInstance)
    {
        delete mInstance; //PRQA S 1521 #RB_DEVIATION_PJ-W3_rcma_1521
    }
}

eventHandler& eventHandler::getInstance()
{
    if (mInstance == nullptr) {
        DIAG_LOG_E << "Instance not created. Call CreateInstance first.";
        throw std::runtime_error("Instance not created. Call createInstance first.");      /* PRQA S 3501 # RB_DEVIATION_PJ-W3_qac_3501*/
    }
    return *mInstance;
}

eventHandler::eventHandler(const ara::com::InstanceIdentifier& f_instance, const std::map<EventID_type, uint16_t>& evtmap):
    rb::diag::skeleton::Svi_SocEventDataSkeleton::Svi_SocEventDataSkeleton{f_instance},
    m_preShutDownFlag{false},
    mEvtSoc2Mcu(evtmap)
{
    DIAG_LOG_I << "eventHandler Construct called.";
    // ! init evmDebounce when program starts, because load configure from config file takes long time
    // std::ignore = evmDebounce::getInstance();

    mTimerToReportEvt.start(10, [this](){this->sendEvtToMcu();}, TimerType::TIMER_TYPE_INFINITY);   /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
    evmDebounce::getInstance().registMatureEventHandler(
        [this](uint16_t evtId, EVENT_STATUS status)->bool{      /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
        return this->addEventList(evtId, status);
        }
        );
    #ifndef UNIT_TEST
    std::ignore = diag::rbcommon::proxy::DiagPowerStateClient::getInstance().subscribePowerState([this](ara::sm::PowerStateType state){
        if (state == ara::sm::PowerStateType::kPowerStatePrepareShutdownEntered)
        {
            DIAG_LOG_W << "disable send event to mcu";
            this->setPreShutDownFlag(true);
        }
    });
    try
    {
        std::ignore = this->OfferService();
    }catch(...)
    {
        DIAG_LOG_E << "eventHandler: offerService got an excepetion";
    }
    #endif
}

ara::core::Future<rb::diag::OutputsetEventStatus> eventHandler::setEventStatus(const EventID_type eventId, const EventStatus_type eventStatus)  /*PRQA S 2666 ++*/
{
    ara::core::Promise<rb::diag::OutputsetEventStatus> promise;

    rb::diag::OutputsetEventStatus ret{};

    DIAG_LOG_W << "setEventStatus. eventid is " << static_cast<uint16_t>(eventId) << " eventStatus is " << static_cast<uint16_t>(eventStatus);
    if(isEventValid(eventId) && isEventStatusValid(eventStatus))
    {
        if(static_cast<bool>(mEvtSoc2Mcu.count(eventId)))
        {
            const uint16_t evt = mEvtSoc2Mcu[eventId];
            evmDebounce::getInstance().setEventStatus(evt, convert(eventStatus));   /*PRQA S 3228 ++*/
            ret.err_code = 0x00u;
        }
// this branch should not be reached
#ifndef UNIT_TEST
        else
        {
            DIAG_LOG_E << "event set is invalid ";
            ret.err_code = 0x01u;
        }
#endif

    }
    else
    {
        ret.err_code = 0x01u;
        DIAG_LOG_E << "value out of range ";
    }

    promise.set_value(ret);

    return promise.get_future();
}

ara::core::Future<rb::diag::OutputsetEventStatusVector> eventHandler::setEventStatusVector(const Vector_EventListItem event_data)    /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    ara::core::Promise<rb::diag::OutputsetEventStatusVector> promise;

    rb::diag::OutputsetEventStatusVector ret{};

    ret.err_code = 0x00u;
    //add logic
    VFaultEvent v_params;
    std::vector<uint8_t> data;
    v_params.clear();
    data.clear();
    for(auto iter = event_data.begin();iter != event_data.end();iter++) /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/ /*PRQA S 4687 #RB_DEVIATION_PJ-W3_qacpp_4687*/
    {
        if(isEventValid((*iter).EVENT_ID) && isEventStatusValid((*iter).EVENT_STATUS))
        {
            if(static_cast<bool>(mEvtSoc2Mcu.count((*iter).EVENT_ID)))
            {
                const uint16_t evt_id = static_cast<uint16_t>((*iter).EVENT_ID);

                data.push_back(static_cast<uint8_t>((evt_id)>> 8) & 0xFFu); //PRQA S 3010 #RB_DEVIATION_PJ-W3_qacpp_3010
                data.push_back(static_cast<uint8_t>((evt_id) & 0xFFu));
                data.push_back(static_cast<uint8_t>((*iter).EVENT_STATUS));

                const uint16_t evt = mEvtSoc2Mcu[(*iter).EVENT_ID];
                const struct FaultEvent fault_evt{evt, convert(iter->EVENT_STATUS)};
                v_params.push_back(fault_evt);
            }
            else
            {
                DIAG_LOG_D << "event set is invalid ";
            }

        }
        else
        {
            DIAG_LOG_D << "event set is invalid ";
        }
    }

    if(!v_params.empty())
    {
        const std::string v_str = bin2hexstr(data, false);
        size_t i = 0;

        for(; (i + 30) < v_str.size();i+=30)
        {
            DIAG_LOG_W << "set event data: " << v_str.substr(i,30);
        }

        DIAG_LOG_W << "set event data: " << v_str.substr(i);
        evmDebounce::getInstance().setEventStatus(v_params);
        ret.err_code = 0x00u;
    }
    else
    {
        ret.err_code = 0x01u;
    }

    promise.set_value(ret);

    return promise.get_future();
}
EventStatus_type eventHandler::getEventStatus(EventID_type eventId)
{
    EventStatus_type status = EventStatus_type::FAULT_STATUS_MAXVALUE;
    if(isEventValid(eventId))
    {
        const uint16_t evt = mEvtSoc2Mcu[eventId];
        status = convert(evmDebounce::getInstance().getEventStatus(evt));
    }
    return status;
}

EVENT_STATUS eventHandler::convert(EventStatus_type status)
{
    const auto iter = mMpEventStatus.find(status);
    if(iter != mMpEventStatus.end())
    {
        return iter->second;
    }
    return EVENT_STATUS::INVALID;
}

EventStatus_type eventHandler::convert(EVENT_STATUS status)
{
    for(const auto &it : mMpEventStatus)
    {
        if( status == it.second )
        {
            return it.first;
        }
    }
    return EventStatus_type::FAULT_STATUS_MAXVALUE;
}

bool eventHandler::isEventValid(const EventID_type eventId)     /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    return (eventId >= static_cast<EventID_type>(0u)) && ( eventId < EventID_type::EVNET_MAXVALUE);
}

bool eventHandler::isEventStatusValid(const EventStatus_type eventStatus)       /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    return (eventStatus >= EventStatus_type::FAULT_STATUS_PASSED) && (eventStatus < EventStatus_type::FAULT_STATUS_MAXVALUE);
}

bool eventHandler::addEventList(uint16_t eventId, EVENT_STATUS status)
{
    std::vector<uint8_t> data;
    data.push_back(static_cast<uint8_t>((eventId >> 8) & 0xFFu));
    data.push_back(static_cast<uint8_t>(eventId & 0xFFu));
    data.push_back(static_cast<uint8_t>(convert(status)));
    mMatureEvtList.push(std::move(data));
    return true;
}

void eventHandler::sendEvtToMcu()
{
    #ifndef UNIT_TEST
    if(getPreShutDownFlag())
    {
        return;
    }
    #endif
    // ! getting&clearing actions must be done atomically
    const auto v = mMatureEvtList.get();
    // mMatureEvtList.clear();
    if(!v.empty())
    {
        std::string status_str{};
        for (uint64_t i = 0; i < v.size(); i += 3)
        {
            const uint16_t eid = static_cast<uint16_t>(static_cast<uint16_t>(static_cast<uint16_t>(v[i]) << 8u) | static_cast<uint16_t>(v[i+1]));    /*PRQA S 3133 # RB_DEVIATION_PJ-W3_qac_3133*/ // this static cast is necessary for compile warning
            std::ignore = status_str.append(std::to_string(eid) + " " + std::to_string(v[i+2]) + ",");
            if (i % 30 == 27)       // print 10 event in 1 line
            {
                DIAG_LOG_W << "sendEvtToMcu: data: " << status_str;
                status_str.clear();
            }
        }
        if (status_str.size() != 0)
        {
            DIAG_LOG_W << "sendEvtToMcu: data: " << status_str;
        }
        std::ignore = evmDispacther::getInstance().sendIncMsg(false, MASTER_MCU, EVENT_STATUS_REPORT, v);
    }
}

#ifndef UNIT_TEST
void eventHandler::setPreShutDownFlag(bool _flag)
{
    m_preShutDownFlag = _flag;
}

bool eventHandler::getPreShutDownFlag() const
{
    return m_preShutDownFlag;
}

void eventHandler::stop()
{
    DIAG_LOG_I << "eventHandler stop";
    mTimerToReportEvt.stop();
    this->StopOfferService();
}
#endif

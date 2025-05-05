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
#include "eventHandlerforAsw.h"
#include "evmDebounce.h"
#include "DiagUtilities.h"
//#include <ctime>
#include "DiagLog.h"

using Diag::EvM::eventHandlerforAsw;
using Diag::EvM::EVENT_STATUS;

namespace Diag
{
namespace EvM
{
static constexpr uint32_t ASW_EVENT_TIMEOUT_THREAD = 100;
}   // end of namespace EvM
}   // end of namespace Diag
std::unique_ptr<eventHandlerforAsw> eventHandlerforAsw::instance = nullptr;

eventHandlerforAsw::eventHandlerforAsw(const std::map<EFaultEventId, uint16_t>& evtmap)
    : m_EventReportProxy{nullptr}
    , isMonitoring{false}
    , recMessageTime{std::chrono::high_resolution_clock::time_point()}
    , mEvtAsw2Mcu(evtmap)
{
    DIAG_LOG_I << "eventHandlerforAsw Construct called.";
    #ifndef UNIT_TEST
    mTimerToMonitor.start(20, [this](){this->checkTimeout();}, TimerType::TIMER_TYPE_INFINITY);     /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
    #endif
    std::ignore = findAndSubscribeMwGw();
}

// Static method to create an instance
void eventHandlerforAsw::createInstance(const std::map<EFaultEventId, uint16_t>& evtmap) {
    if (instance == nullptr) {
        instance = std::make_unique<eventHandlerforAsw>(evtmap);
    }
}

eventHandlerforAsw& eventHandlerforAsw::getInstance()
{
    if (instance == nullptr) {
        DIAG_LOG_E << "Instance not created. Call CreateInstance first.";
        throw std::runtime_error("Instance not created. Call createInstance first.");      /* PRQA S 3501 # RB_DEVIATION_PJ-W3_qac_3501*/
    }
    return *instance;
}

#ifndef UNIT_TEST
void Diag::EvM::receiveGwMsg(eventHandlerforAsw* pEventHandlerforAsw)
{
    if (pEventHandlerforAsw == nullptr)
    {
        DIAG_LOG_E << "pEventHandlerforAsw is nullptr";
    }
    else
    {
        const auto result = pEventHandlerforAsw->m_EventReportProxy->eventdata.GetNewSamples(
            [pEventHandlerforAsw](const ara::com::SamplePtr<const vector_FaultEventListItem> l_samples) {   /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
                // log the inc data
                // DIAG_LOG_I(pEventHandlerforAsw->m_logger) << "Received SocInc data ";
                pEventHandlerforAsw->startMonitoring();
                pEventHandlerforAsw->processGwMsg(*l_samples);
            });

        if (!result.HasValue())
        {
            DIAG_LOG_E << "No SocInc data samples received!";
        }
    }
}
#endif

void eventHandlerforAsw::processGwMsg(vector_FaultEventListItem obj)
{
    //add logic
    VFaultEvent v_params;
    std::vector<uint8_t> data;
    v_params.clear();
    data.clear();
    for(auto iter = obj.begin();iter != obj.end();iter++)   /*PRQA S 4297 #RB_DEVIATION_PJ-W3_qac_4297*/ /*PRQA S 4687 #RB_DEVIATION_PJ-W3_qacpp_4687*/
    {
        if(isEventValid((*iter).FAULTEVENT_ID) && isEventStatusValid((*iter).FAULTEVENT_STATUS))
        {
            if(static_cast<bool>(mEvtAsw2Mcu.count((*iter).FAULTEVENT_ID)))
            {
                const uint16_t evt_id = static_cast<uint16_t>((*iter).FAULTEVENT_ID);

                data.push_back(static_cast<uint8_t>((evt_id)>> 8) & 0xFFu); //PRQA S 3010 #RB_DEVIATION_PJ-W3_qacpp_3010
                data.push_back(static_cast<uint8_t>((evt_id) & 0xFFu));
                data.push_back(static_cast<uint8_t>((*iter).FAULTEVENT_STATUS));

                const uint16_t evt = mEvtAsw2Mcu[(*iter).FAULTEVENT_ID];
                const struct FaultEvent fault_evt{evt, convert(iter->FAULTEVENT_STATUS)};
                v_params.push_back(fault_evt);
            }
            else
            {
                // TODO: uncomment after bug of logger in multi-threads fixed
                // DIAG_LOG_D(m_logger) << "event set is invalid ";
            }

        }
        else
        {
            // DIAG_LOG_D(m_logger) << "event set is invalid "<< static_cast<uint8_t> ((*iter).FAULTEVENT_ID);
        }
    }
    if(!v_params.empty())
    {
        // const std::string v_str = bin2hexstr(data, false);
        // size_t i = 0;

        // for(; (i + 30) < v_str.size();i+=30)
        // {
        //     DIAG_LOG_W << "set event data: " << v_str.substr(i,30);
        // }

        // DIAG_LOG_W << "set event data: " << v_str.substr(i);
        DIAG_LOG_D << "set Asw event data";
        evmDebounce::getInstance().setEventStatus(v_params);
    }
}

bool eventHandlerforAsw::findAndSubscribeMwGw()
{
    DIAG_LOG_I << "enter findAndSubscribeMwGw.";
    constexpr bool ret{false};

    #ifdef VRTE_R2408
    const ara::com::InstanceIdentifier insIden("1");
    #else
    ara::com::InstanceIdentifier insIden("event");
    #endif

    std::ignore = rb::com::mwgw::event::proxy::EventReportProxy::StartFindService([this](ara::com::ServiceHandleContainer<rb::com::mwgw::event::proxy::EventReportProxy::HandleType> f_container, ara::com::FindServiceHandle f_handle) {       /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
#ifndef UNIT_TEST
        // ignore not used f_handle parameter to avoid compiler warning
        std::ignore = f_handle;
        DIAG_LOG_I << "Found Service handler is called, f_container size is " << f_container.size();
        
        if (f_container.size() > 0 && m_EventReportProxy == nullptr)
        {
            DIAG_LOG_I << "Set proxy for Service Instance";
            m_EventReportProxy = std::make_unique<rb::com::mwgw::event::proxy::EventReportProxy>(f_container[0U]);
            DIAG_LOG_I << " subscribe";
            std::ignore = m_EventReportProxy->eventdata.Subscribe(1);
            std::ignore = m_EventReportProxy->eventdata.SetReceiveHandler([this](){receiveGwMsg(this);});       /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
        }
        else
        {
            DIAG_LOG_I << "m_EventReportProxy is not nullptr or f_container size is " << f_container.size();
        }
#endif
    }, insIden);
    DIAG_LOG_I << "exit findAndSubscribeMwGw.";
    return ret;
}

EFaultEventStatus eventHandlerforAsw::getEventStatus(const EFaultEventId eventId)
{
    EFaultEventStatus status = EFaultEventStatus::FAULT_STATUS_INVALID;
    if(isEventValid(eventId))
    {
        const uint16_t evt = mEvtAsw2Mcu[eventId];
        status = convert(evmDebounce::getInstance().getEventStatus(evt));
    }
    return status;
}

EVENT_STATUS eventHandlerforAsw::convert(EFaultEventStatus status)
{
    const auto iter = mMapEventStatus.find(status);
    if(iter != mMapEventStatus.end())
    {
        return iter->second;
    }
    return EVENT_STATUS::INVALID;
}

EFaultEventStatus eventHandlerforAsw::convert(EVENT_STATUS status)
{
    for(const auto &it : mMapEventStatus)
    {
        if( status == it.second )
        {
            return it.first;
        }
    }
    return EFaultEventStatus::FAULT_STATUS_INVALID;
}

bool eventHandlerforAsw::isEventValid(const EFaultEventId eventId)      /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    return (eventId >= static_cast<EFaultEventId>(0u)) && ( eventId < EFaultEventId::EFAULTEVENTID_MAX_COUNT);
}

bool eventHandlerforAsw::isEventStatusValid(const EFaultEventStatus eventStatus)        /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    return (eventStatus >= EFaultEventStatus::FAULT_STATUS_PASSED) && (eventStatus < EFaultEventStatus::FAULT_STATUS_INVALID);
}

#ifndef UNIT_TEST
void eventHandlerforAsw::stop()
{
    DIAG_LOG_W << "eventHandlerforAsw stop";
    stopMonitoring();
    mTimerToMonitor.stop();
    if(nullptr != m_EventReportProxy)
    {
        m_EventReportProxy->eventdata.Unsubscribe();
        std::ignore = m_EventReportProxy->eventdata.UnsetReceiveHandler();
        DIAG_LOG_W << "m_EventReportProxy is not nullptr, set m_EventReportProxy to nullptr";
        m_EventReportProxy.reset(nullptr);
    }
    else
    {
        DIAG_LOG_W << "m_EventReportProxy is nullptr";
    }
}

void eventHandlerforAsw::startMonitoring()
{
    isMonitoring.store(true);
    recMessageTime = std::chrono::high_resolution_clock::now();
}

void eventHandlerforAsw::stopMonitoring() 
{
    if (isMonitoring.load())
    {
        isMonitoring.store(false);
    }
}
void eventHandlerforAsw::checkTimeout() 
{
    if (isMonitoring.load())
    {
        const auto currentTime = std::chrono::high_resolution_clock::now();
        const auto elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - recMessageTime).count();

        if (elapsedTime > ASW_EVENT_TIMEOUT_THREAD) 
        {
            DIAG_LOG_E << "receive asw msg timeout";
            isMonitoring = false;
        }
    }
}
#endif

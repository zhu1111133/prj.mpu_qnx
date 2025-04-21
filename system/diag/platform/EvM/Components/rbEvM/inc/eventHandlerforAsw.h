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

#ifndef EVENTHANDLERFORASW_H
#define EVENTHANDLERFORASW_H
/* Include std libraries */
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
#include <chrono>
#include <tuple>
/* Include generated proxy-skeletons and impl_types*/
#include "evmDebounce.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "rb/com/mwgw/event/eventreport_proxy.h"
#include "DiagTimer.h"

namespace Diag
{
namespace EvM
{

class eventHandlerforAsw
{
    friend void receiveGwMsg(eventHandlerforAsw* pEventHandlerforAsw); //PRQA S 2107 #RB_DEVIATION_PJ-W3_qacpp_2107
private:
    std::unique_ptr<rb::com::mwgw::event::proxy::EventReportProxy> m_EventReportProxy;
    std::atomic_bool isMonitoring;
    DiagTimer mTimerToMonitor{};
    std::chrono::high_resolution_clock::time_point recMessageTime;
    eventHandlerforAsw();
    bool findAndSubscribeMwGw();

    std::map<EFaultEventStatus, EVENT_STATUS> mMapEventStatus{
        std::make_pair(EFaultEventStatus::FAULT_STATUS_PASSED, EVENT_STATUS::PASSED),
        std::make_pair(EFaultEventStatus::FAULT_STATUS_FAILED, EVENT_STATUS::FAILED),
        std::make_pair(EFaultEventStatus::FAULT_STATUS_PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_pair(EFaultEventStatus::FAULT_STATUS_PREFAILED, EVENT_STATUS::PREFAILED)
    };
    std::map<EFaultEventId, uint16_t> mEvtAsw2Mcu;
    static std::unique_ptr<eventHandlerforAsw> instance;
public:
    eventHandlerforAsw(const eventHandlerforAsw&) = delete;
    eventHandlerforAsw(const eventHandlerforAsw&&) = delete;
    eventHandlerforAsw& operator=(const eventHandlerforAsw&) = delete;
    eventHandlerforAsw& operator=(eventHandlerforAsw&&) = delete;
    eventHandlerforAsw(const std::map<EFaultEventId, uint16_t>& evtmap); //PRQA S 2203 #RB_DEVIATION_PJ-W3_qacpp_2203

    static void createInstance(const std::map<EFaultEventId, uint16_t>& evtmap);
    ~eventHandlerforAsw() = default;

    static eventHandlerforAsw& getInstance();

    void processGwMsg(vector_FaultEventListItem obj);

    EFaultEventStatus getEventStatus(const EFaultEventId eventId);

    bool isEventValid(const EFaultEventId eventId);
    bool isEventStatusValid(const EFaultEventStatus eventStatus);

    EVENT_STATUS convert(EFaultEventStatus status);
    EFaultEventStatus convert(EVENT_STATUS status);
    void stop();
    void startMonitoring();
    void stopMonitoring();
    void checkTimeout();
};

void receiveGwMsg(eventHandlerforAsw* pEventHandlerforAsw);

}   // end of namespace EvM
}   // end of namespace Diag

#endif

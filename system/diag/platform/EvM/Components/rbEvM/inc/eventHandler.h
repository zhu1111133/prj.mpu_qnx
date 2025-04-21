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

#ifndef EVENTHANDLER_H
#define EVENTHANDLER_H

/* Include std libraries */
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
#include <chrono>
#include <tuple>
#include <mutex>
/* Include generated proxy-skeletons and impl_types*/

/* Include ara-libs */
#include "DiagType.h"
#include "impl_type_eventid_type.h"
#include "impl_type_eventstatus_type.h"
#include "rb/diag/svi_soceventdata_common.h"
#include "rb/diag/svi_soceventdata_skeleton.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "DiagTimer.h"
#include "evmDebounce.h"

namespace Diag
{
namespace EvM
{

template <typename T>
class safeVector
{
private:
    std::vector<T> mVec;
    std::mutex mMtx;
public:
    void clear()
    {
        std::unique_lock<std::mutex> lk(mMtx);
        mVec.clear();
    };
#ifndef UNIT_TEST
    bool empty()
    {
        std::unique_lock<std::mutex> lk(mMtx);
        return mVec.empty();
    };
#endif
    std::vector<T> get()
    {
        const std::unique_lock<std::mutex> lk(mMtx);
        std::vector<T> vec = mVec;
        mVec.clear();
        return vec;
    };
    void push(std::vector<T> v)
    {
        const std::unique_lock<std::mutex> lk(mMtx);
        std::ignore = mVec.insert(mVec.end(), v.cbegin(), v.cend());
    };
    void push(T* arr, size_t size)
    {
        if(arr)
        {
            std::vector<T> v;
            v.assign(arr, arr + size);
            push(v);
        }
    };
    size_t size()
    {
        std::unique_lock<std::mutex> lk(mMtx);
        return mVec.size();
    }
    T operator[](uint32_t n) //PRQA S 2140 #RB_DEVIATION_PJ-W3_qacpp_2140
    {
        std::unique_lock<std::mutex> lk(mMtx);
        return mVec[n];
    }
};

class eventHandler
: public rb::diag::skeleton::Svi_SocEventDataSkeleton
{
    using SafeVector = safeVector<uint8_t>;
private:
    bool m_preShutDownFlag;
    DiagTimer mTimerToReportEvt{};
    SafeVector mMatureEvtList{};
    std::map<EventStatus_type, EVENT_STATUS> mMpEventStatus{
        std::make_pair(EventStatus_type::FAULT_STATUS_PASSED, EVENT_STATUS::PASSED),
        std::make_pair(EventStatus_type::FAULT_STATUS_FAILED, EVENT_STATUS::FAILED),
        std::make_pair(EventStatus_type::FAULT_STATUS_PREPASSED, EVENT_STATUS::PREPASSED),
        std::make_pair(EventStatus_type::FAULT_STATUS_PREFAILED, EVENT_STATUS::PREFAILED)
    };
    void setPreShutDownFlag(bool _flag);
    std::map<EventID_type, uint16_t> mEvtSoc2Mcu;
    static eventHandler* mInstance;

public:
    eventHandler(const eventHandler&) = delete;
    eventHandler(const eventHandler&&) = delete;
    eventHandler& operator=(const eventHandler&) = delete;
    eventHandler(const ara::com::InstanceIdentifier& f_instance,const std::map<EventID_type, uint16_t>& evtmap);
    ~eventHandler(); /*PRQA S 2135 # RB_DEVIATION_PJ-W3_qac_2135*/
    static void createInstance(const std::map<EventID_type, uint16_t>& evtmap);
    static eventHandler& getInstance();
    ara::core::Future<rb::diag::OutputsetEventStatus> setEventStatus(const EventID_type eventId, const EventStatus_type eventStatus) override;
    ara::core::Future<rb::diag::OutputsetEventStatusVector> setEventStatusVector(const Vector_EventListItem event_data) override;
    EventStatus_type getEventStatus(EventID_type eventId);

    bool isEventValid(const EventID_type eventId);
    bool isEventStatusValid(const EventStatus_type eventStatus);
    bool addEventList(uint16_t eventId, EVENT_STATUS status);
    EVENT_STATUS convert(EventStatus_type status);
    EventStatus_type convert(EVENT_STATUS status);
    void stop();
    void sendEvtToMcu();
    bool getPreShutDownFlag() const;
    
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif

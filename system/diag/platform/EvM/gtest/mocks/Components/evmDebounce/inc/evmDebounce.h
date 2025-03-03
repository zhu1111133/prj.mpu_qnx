#ifndef _EVENT_DEBOUNCE_H_
#define _EVENT_DEBOUNCE_H_


#include "gmock/gmock.h"
#include <cstdint>

namespace Diag
{
namespace EvM
{

enum EVENT_STATUS : uint8_t
{
    PASSED,
    FAILED,
    PREPASSED,
    PREFAILED,
    INVALID
};

struct FaultEvent
{
    uint16_t m_evtId;
    EVENT_STATUS m_status;
    bool operator==(const FaultEvent& rhs) const
    {
        return ((m_evtId == rhs.m_evtId)
            && (m_status == rhs.m_status));
    }

    // bool operator==(const FaultEvent lhs, const FaultEvent rhs)
    // {
    //     return ((lhs.m_evtId == rhs.m_evtId)
    //         && (lhs.m_status == rhs.m_status));
    // }
};
using VFaultEvent = std::vector<struct FaultEvent>;

enum EventType : uint8_t
{
    COUNT = 0,
    TIMER
};

using NotifyMatureEvent = std::function<bool(uint16_t event, EVENT_STATUS status)>;

class TimerTaskThread
{
public:
    static TimerTaskThread& getInstance(){
        static TimerTaskThread sInstance;
        return sInstance;
    }
    void stop(){};
};

class EventStatus
{

};

class evmDebounce
{
    // tuple<prepass-limitation, prefailed-limitation, EventType, EventStatus>
    using EventSetting = std::tuple<uint32_t, uint32_t, EventType, std::shared_ptr<EventStatus>>;
public:
    static evmDebounce& getInstance();

    MOCK_METHOD(void, setEventStatus, (uint16_t evtId, EVENT_STATUS status));
    MOCK_METHOD(void, setEventStatus, (VFaultEvent& v));
    MOCK_METHOD(EVENT_STATUS, getEventStatus, (uint16_t evtId));
    MOCK_METHOD(NotifyMatureEvent, getMatureEventHandler, ());
    void registMatureEventHandler(NotifyMatureEvent observer)
    {
        uint16_t event = 0x0u;
        EVENT_STATUS status = EVENT_STATUS::FAILED;
        if(observer)
        {
            observer(event, status);
        }
    }
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif //_EVENT_DEBOUNCE_H_
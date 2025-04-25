#ifndef EVENT_DEBOUNCE_H
#define EVENT_DEBOUNCE_H

#include <map>
#include <memory>
#include "EventCountStatus.h"
#include "EventTimerStatus.h"
namespace Diag
{
namespace EvM
{

enum class EventType : uint8_t
{
    COUNT = 0,
    TIMER
};

struct FaultEvent
{
    uint16_t m_evtId;
    EVENT_STATUS m_status;
};
using VFaultEvent = std::vector<struct FaultEvent>;
using EventSetting = std::tuple<uint32_t, uint32_t, EventType, std::shared_ptr<EventStatus>>;
class evmDebounce
{
public:
    evmDebounce(const evmDebounce&) = delete;
    evmDebounce& operator=(const evmDebounce&) = delete;
    evmDebounce(const std::map<uint16_t, EventSetting>& evtdebouce); //PRQA S 2203 #RB_DEVIATION_PJ-W3_qacpp_2203
    ~evmDebounce() = default;
    static void createInstance(const std::map<uint16_t, EventSetting>& evtdebouce);
    static evmDebounce& getInstance();

    void setEventStatus(uint16_t evtId, EVENT_STATUS status);
    void setEventStatus(VFaultEvent& v);
    EVENT_STATUS getEventStatus(uint16_t evtId);
    void registMatureEventHandler(NotifyMatureEvent observer);
    NotifyMatureEvent getMatureEventHandler() const;

private:
    NotifyMatureEvent mMatureEventHandler;
    std::map<uint16_t, EventSetting> mEventList;
    static std::unique_ptr<evmDebounce> instance;
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif //EVENT_DEBOUNCE_H

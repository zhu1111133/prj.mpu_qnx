#ifndef MSG_LOOP_INCLUDE_EVENT_ID_HPP
#define MSG_LOOP_INCLUDE_EVENT_ID_HPP

#include <sstream>
#include <map>
#include <memory>

namespace stm
{
namespace msg_loop
{

enum class EventId : std::uint16_t
{
    EventAnonymous,
    EventFgmManager,

    EventEcuModeManager,

    EventEcuResetRequest,
    EventUpdateRequest,
    EventSuperVision,
    EventOsmState,                  // legacy event
    EventStartUpManager,
    EventPowerManager,
    EventTriggerInOutSysModeFg,
    EventTriggerInOutHlAppFg,
    EventLauncher,
};

using SrcEventId = EventId;
using DstEventId = EventId;

inline std::ostringstream& operator<<(std::ostringstream& out, const EventId& eventId)
{
    static std::map<EventId, std::string> eventmap =         /*PRQA S 2328*/
        {
            {EventId::EventAnonymous, "EventAnonymous"},
            {EventId::EventFgmManager, "EventFgmManager"},
            {EventId::EventEcuResetRequest, "EventEcuResetRequest"},
            {EventId::EventUpdateRequest, "EventUpdateRequest"},
            {EventId::EventSuperVision, "EventSuperVision"},
            {EventId::EventOsmState, "EventOsmState"},
            {EventId::EventStartUpManager, "EventStartUpManager"},
            {EventId::EventPowerManager, "EventPowerManager"},
            {EventId::EventTriggerInOutSysModeFg, "EventTriggerInOutSysModeFg"},
            {EventId::EventTriggerInOutHlAppFg,"EventTriggerInOutHlAppFg"},
            {EventId::EventLauncher,"EventLauncher"},
        };

    if (eventmap.count(eventId) != 0) {
        out << eventmap[eventId];
    }
    else {
        out << "need defined in " << __builtin_FILE();
    }

    return out;
}

}  // namespace msg_loop
}  // namespace stm

using stm::msg_loop::EventId;   /*PRQA S 2523*/

#endif  // MSG_LOOP_INCLUDE_EVENT_ID_HPP

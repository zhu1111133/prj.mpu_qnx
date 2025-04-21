#ifndef MSG_LOOP_INCLUDE_EVENT_ID_HPP
#define MSG_LOOP_INCLUDE_EVENT_ID_HPP

#include <sstream>
#include <memory>
#include <iostream>
#include <array>
#include <utility>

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
    Count
};

using SrcEventId = EventId;
using DstEventId = EventId;

constexpr std::array<std::pair<EventId, const char*>, static_cast<size_t>(EventId::Count)> eventArray = {{
    {EventId::EventAnonymous, "EventAnonymous"},
    {EventId::EventFgmManager, "EventFgmManager"},
    {EventId::EventEcuModeManager, "EventEcuModeManager"},
    {EventId::EventEcuResetRequest, "EventEcuResetRequest"},
    {EventId::EventUpdateRequest, "EventUpdateRequest"},
    {EventId::EventSuperVision, "EventSuperVision"},
    {EventId::EventOsmState, "EventOsmState"},
    {EventId::EventStartUpManager, "EventStartUpManager"},
    {EventId::EventPowerManager, "EventPowerManager"},
    {EventId::EventTriggerInOutSysModeFg, "EventTriggerInOutSysModeFg"},
    {EventId::EventTriggerInOutHlAppFg, "EventTriggerInOutHlAppFg"},
    {EventId::EventLauncher, "EventLauncher"},
}};

inline std::ostringstream& operator<<(std::ostringstream& out, const EventId& eventId)
{
    const std::ios::fmtflags ostFlag(out.flags());

    for (const auto& pair : eventArray) {
        if (pair.first == eventId) {
            out << pair.second;
            out.flags(ostFlag);  // Restore original flags
            return out;
        }
    }

    out << "need defined in " << __builtin_FILE();
    out.flags(ostFlag);  // Restore original flags
    return out;
}

}  // namespace msg_loop
}  // namespace stm

using stm::msg_loop::EventId;   /*PRQA S 2523*/

#endif  // MSG_LOOP_INCLUDE_EVENT_ID_HPP

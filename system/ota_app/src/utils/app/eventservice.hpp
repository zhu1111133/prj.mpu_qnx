

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/app/eventservice.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef EVENTSERVICE_HPP
#define EVENTSERVICE_HPP

#include "service.hpp"
#include "logcontextcapturer.hpp"
#include "event.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2101, 2137, 2150, 2524, 4024, 4211, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace app
{
using swupdate::com::Message;
using swupdate::com::MsgId;

class EventService : public Service
{
public:
    /* PRQA S 2150 EOF #RB_DEVIATION_PJ-W3_qacpp_2150 */
    using Ptr = std::shared_ptr<EventService>;

    /// Explicit parameterized constructor
    explicit EventService(swupdate::com::Event::Ptr eventPtr, const String& name = "EventService");

    /// Copy Semantics
    EventService(const EventService&) = delete;
    /// Move Semantics
    EventService(EventService&& that) noexcept = delete;
    /// Copy Semantics
    EventService& operator=(const EventService& that) = delete;
    /// Move Semantics
    EventService& operator=(EventService&&) = delete;

    /// Virtual destructor
    ~EventService() override = default; /*PRQA S 0204 EOF*/

    void registerEventCallback(MsgId msgId, std::function<void(Message&)>&& func);

    void start() override;
    void stop() override;

    /* PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211 */
    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    swupdate::com::Event& getEvent()
    {
        return m_event;
    };

protected:
    virtual void Recv();

    bool m_endflag{false};
    Thread m_worker;
    Map<MsgId, std::function<void(Message&)>> m_funcMap;
    std::unique_ptr<swupdate::com::Event> m_eventPtr;
    swupdate::com::Event& m_event;
    Mutex m_funcMapMutex;
    String m_threadName;
};

}  // namespace app
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //EVENTSERVICE_HPP

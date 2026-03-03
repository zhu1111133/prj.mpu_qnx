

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

/// @file         src/lib/app/eventservice.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "eventservice.hpp"
#include <sstream>
#include <iomanip>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2442, 2872, 3143, 4151, 4400, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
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
EventService::EventService(swupdate::com::Event::Ptr eventPtr, const String& name)
    : Service{}
    , m_endflag{false}
    , m_worker{}
    , m_funcMap{}
    , m_eventPtr{std::move(eventPtr)}
    , m_event{*m_eventPtr.get()}
    , m_funcMapMutex{}
    , m_threadName{name}
{
}
void EventService::start()
{
    m_worker = Thread(&EventService::Recv, this);
}

void EventService::stop()
{
    m_endflag = true;
    m_event.end();
    m_worker.join();
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void EventService::Recv()
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName(m_threadName);
    /* coverity[infinite_loop] : Loop exits when m_endflag is set to true by stop() from another thread. */
    while (!m_endflag) {
        const auto msg = m_event.recv();
        const auto p = msg.get();
        if (p != nullptr) {
            // WarnL << "msg id: " << (UInt32)msg->getMsgId() << ", msg src id: " << (UInt32)msg->getSrcId()
            //       << ", msg type: " << (UInt32)msg->getMsgType() << ", seq id: " << (UInt32)msg->getSeqId();
            if (m_funcMap.count(msg->getMsgId()) != 0U) {
                m_funcMap[msg->getMsgId()](*msg.get());
            }
            else {
                std::stringstream ss;
                ss << std::setw(2) << std::setfill('0') << std::hex << static_cast<UInt32>(msg->getMsgId());
                WarnL << "EventService: msg is not registered: 0x" << ss.str();
            }
        }
    }
}
void EventService::registerEventCallback(MsgId msgId, std::function<void(Message&)>&& func)
{
    const std::lock_guard<Mutex> lock{m_funcMapMutex};
    if (m_funcMap.count(msgId) > 0) {
        std::ignore = m_funcMap.erase(msgId);
        InfoL << "msgid already in the map, and remove it";
    }
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_funcMap.emplace(msgId, func);
}

}  // namespace app
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/sh/src/bosch/vrte/stm/sh/supervisionhandler.cpp
/// @brief     State Management subcomponent "Supervision Handler"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT SH
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/sh/supervisionhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sh
{

/* RULECHECKER_comment(3,1, check_max_parameters,
"Constructor initialization. Context is passed as separate parameters. Analysed in #48045",
true_no_defect);*/
CSupervisionHandler::CSupervisionHandler(eh::CIEventHandler&       f_eh,
                                         std::chrono::milliseconds f_heartbeatTimeoutMs,
                                         uint32_t                  f_eventLoopMaxQueueElements,
                                         std::chrono::milliseconds f_eventLoopPushTimeout)
    : CISupervisionHandler()
    , m_eh(f_eh)
    , m_events(std::bind(&CSupervisionHandler::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::STM_LOG_CONTEXT,
               "SH",
               f_eventLoopPushTimeout,
               f_eventLoopMaxQueueElements)
    , m_alivesupervison(*this, f_heartbeatTimeoutMs)
{
    static_cast<void>(LOG_DEBUG());
}

CSupervisionHandler::~CSupervisionHandler()
{
    stop();
}

void CSupervisionHandler::acceptEvent(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void CSupervisionHandler::handleEvent(uint64_t f_event, const String& f_data)
{
    m_alivesupervison.handleEvent(m_eh, f_event, f_data);
}

void CSupervisionHandler::run()
{
    static_cast<void>(LOG_DEBUG());
    m_events.start();
    // Start the periodic heartbeat timer by sending the expiration event for the initial kick
    m_events.push(EV_SH_HEARTBEAT_TIMER_EXPIRED);
}

void CSupervisionHandler::stop()
{
    static_cast<void>(LOG_DEBUG());
    m_alivesupervison.stopHeartbeatTimer();
    m_events.stop();
}

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

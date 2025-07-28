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
/// @file      libs/sh/include/bosch/vrte/stm/sh/alivesupervision.hpp
/// @brief     "Alive Supervison" which is one of the supervision mechanisms
///            of the "Supervision Handler"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SH_ALIVESUPERVISION_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_ALIVESUPERVISION_HPP_INCLUDED

#include <cstdint>

#include "ara/core/steady_clock.h"

#include "bosch/vrte/stm/timeout.hpp"
#include "bosch/vrte/stm/types.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
class CIEventHandler;
}
namespace sh
{

class CISupervisionHandler;

class CAliveSupervision
{
public:
    /// @brief Constructor
    explicit CAliveSupervision(CISupervisionHandler& f_sh, std::chrono::milliseconds f_heartbeatPeriod);

    /// @brief Start the heartbeat timer
    void startHeartbeatTimer();

    /// @brief Stop the heartbeat timer
    void stopHeartbeatTimer();

    /// @brief Callback to handle events received by the supervison handler
    /// @param f_eh    : Reference to the event handler
    /// @param f_event : Received event
    /// @param f_data  : Event payload
    void handleEvent(eh::CIEventHandler& f_eh, uint64_t f_event, const String& f_data = String());

protected:
    CISupervisionHandler&              m_sh;
    unsigned long                      m_heartbeatCounter = 0UL;
    CTimeout                           m_heartbeatTimer;
    std::chrono::milliseconds          m_heartbeatPeriod;
    std::chrono::milliseconds          m_accumulatedHeartbeatPeriod = std::chrono::milliseconds(0);
    std::chrono::milliseconds          m_maxAliveTokenResponse      = std::chrono::milliseconds(0);
    ara::core::SteadyClock::time_point m_aliveTokensSent;
    Vector<String>                     m_supervisedComponents;
    Vector<String>                     m_unconfirmedComponents;
    const std::chrono::milliseconds    m_logHeartbeatPeriod{5000};
};

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SH_ALIVESUPERVISION_HPP_INCLUDED

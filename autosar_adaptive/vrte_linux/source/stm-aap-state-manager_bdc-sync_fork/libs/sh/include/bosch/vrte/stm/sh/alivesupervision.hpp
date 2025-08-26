//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/sh/include/bosch/vrte/stm/sh/alivesupervision.hpp
/// @brief     "Alive Supervison" which is one of the supervision mechanisms
///            of the "Supervision Handler"
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SH_ALIVESUPERVISION_HPP_INCLUDED
#define BOSCH_VRTE_STM_SH_ALIVESUPERVISION_HPP_INCLUDED

#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

#include "bosch/vrte/stm/timeoutthread.hpp"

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

using namespace std::chrono_literals;

class CISupervisionHandler;

class CAliveSupervision
{
public:
    /// @brief Constructor
    explicit CAliveSupervision(CISupervisionHandler& f_sh, std::chrono::milliseconds f_heartbeatPeriod);

    /// @brief Destructor
    virtual ~CAliveSupervision() = default;

    /// @brief Start the heartbeat timer
    void startHeartbeatTimer();

    /// @brief Stop the heartbeat timer
    void stopHeartbeatTimer();

    /// @brief Callback to handle events received by the supervison handler
    /// @param f_eh    : Reference to the event handler
    /// @param f_event : Received event
    /// @param f_data  : Event payload
    void handleEvent(eh::CIEventHandler& f_eh, uint64_t f_event, const std::string& f_data = std::string());

protected:
    CISupervisionHandler&                              m_sh;
    unsigned long                                      m_heartbeatCounter = 0;
    CTimeoutThread                                     m_heartbeatTimer;
    std::chrono::milliseconds                          m_heartbeatPeriod;
    std::chrono::milliseconds                          m_accumulatedHeartbeatPeriod = 0ms;
    std::chrono::milliseconds                          m_maxAliveTokenResponse      = 0ms;
    std::chrono::time_point<std::chrono::steady_clock> m_aliveTokensSent;
    std::vector<std::string>                           m_supervisedComponents;
    std::vector<std::string>                           m_unconfirmedComponents;
};

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SH_ALIVESUPERVISION_HPP_INCLUDED

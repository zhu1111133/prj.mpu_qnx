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
/// @file      libs/sh/src/bosch/vrte/stm/sh/alivesupervision.cpp
/// @brief     "Alive Supervison" which is one of the supervision mechanisms
///            of the "Supervision Handler"
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <algorithm>

#define STM_LOG_CONTEXT SH
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/event.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/sh/alivesupervision.hpp"
#include "bosch/vrte/stm/sh/isupervisionhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace sh
{

CAliveSupervision::CAliveSupervision(CISupervisionHandler& f_sh, std::chrono::milliseconds f_heartbeatPeriod)
    : m_sh(f_sh)
    , m_heartbeatTimer("HeartbeatTimer", false)
    , m_heartbeatPeriod(f_heartbeatPeriod)
    , m_aliveTokensSent(ara::core::SteadyClock::now())
    , m_supervisedComponents{}
    , m_unconfirmedComponents{}
{
    static_cast<void>(LOG_DEBUG());
}

void CAliveSupervision::startHeartbeatTimer()
{
    bool ret{false};
    ret = m_heartbeatTimer.start(m_heartbeatPeriod, [this]() { m_sh.acceptEvent(EV_SH_HEARTBEAT_TIMER_EXPIRED); });

    if (!ret)
    {
        LOG_ERROR() << "Could not start heart beat timer";
    }
}

void CAliveSupervision::stopHeartbeatTimer()
{
    m_heartbeatTimer.abort();
}

void CAliveSupervision::handleEvent(eh::CIEventHandler& f_eh, uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_CLIENT_REGISTERED:
    {
        m_supervisedComponents.push_back(f_data);

        LOG_INFO() << "Client " << quote(f_data) << " registered at alive supervision";
    }
    break;

    case EV_EH_CLIENT_DEREGISTERED:
    {
        auto const it{std::remove(m_supervisedComponents.begin(), m_supervisedComponents.end(), f_data)};

        if (it == m_supervisedComponents.end())
        {
            LOG_ERROR() << "Client " << quote(f_data)
                        << " deregistered from alive supervision although it is not registered";
        }
        else
        {
            (void)m_supervisedComponents.erase(it, m_supervisedComponents.cend());

            // Also remove the entry (if one exists) in the unconfirmed components
            // vector for the just de-registered component.
            auto const unconfirmIt{std::remove(m_unconfirmedComponents.begin(), m_unconfirmedComponents.end(), f_data)};
            (void)m_unconfirmedComponents.erase(unconfirmIt, m_unconfirmedComponents.cend());
            LOG_INFO() << "Client " << quote(f_data) << " deregistered from alive supervision";
        }
    }
    break;

    case EV_SH_ALIVE_TOKEN_RESPONSE:
    {
        auto const it{std::remove(m_unconfirmedComponents.begin(), m_unconfirmedComponents.end(), f_data)};

        if (it == m_unconfirmedComponents.end())
        {
            LOG_ERROR() << "Received alive token response from client " << quote(f_data)
                        << " although no alive token was sent";
        }
        else
        {
            (void)m_unconfirmedComponents.erase(it, m_unconfirmedComponents.cend());
        }

        // All registered clients replied with an alive token response event. So we can report the heartbeat.
        if (m_unconfirmedComponents.empty())
        {
            // Measure the alive token response time for this particular client
            auto l_aliveTokenResponse{std::chrono::duration_cast<std::chrono::milliseconds>(
                ara::core::SteadyClock::now() - m_aliveTokensSent)};

            // Store highest alive token response time duration for statistical logging purposes
            if (l_aliveTokenResponse > m_maxAliveTokenResponse)
            {
                m_maxAliveTokenResponse = l_aliveTokenResponse;
            }

            if (0UL == m_heartbeatCounter)
            {
                LOG_INFO() << "Heartbeat (initial) (response time = " << m_maxAliveTokenResponse.count() << " ms for "
                           << m_supervisedComponents.size() << " clients)";
            }

            m_heartbeatCounter++;

            m_sh.reportAliveSupervisionHeartbeat();
        }
    }
    break;

    case EV_SH_HEARTBEAT_TIMER_EXPIRED:
    {
        if (m_unconfirmedComponents.empty())
        {
            m_accumulatedHeartbeatPeriod += m_heartbeatPeriod;

            if (m_accumulatedHeartbeatPeriod >= m_logHeartbeatPeriod)
            {
                LOG_INFO() << "Heartbeat ("
                           << std::chrono::duration_cast<std::chrono::seconds>(m_logHeartbeatPeriod).count()
                           << " seconds) (max response time = " << m_maxAliveTokenResponse.count() << " ms for "
                           << m_supervisedComponents.size() << " clients)";

                m_accumulatedHeartbeatPeriod = std::chrono::milliseconds(0);
            }

            m_unconfirmedComponents = m_supervisedComponents;

            // Memorize the time when the alive tokens are send to the clients for later response time measurement
            m_aliveTokensSent = ara::core::SteadyClock::now();

            startHeartbeatTimer();

            f_eh.acceptEvent(EV_SH_ALIVE_TOKEN);
        }
        else
        {
            LOG_ERROR() << "Heartbeat failure !"; /** \note Log used for BT */

            for (auto const& component : m_unconfirmedComponents)
            {
                LOG_ERROR() << "Missing alive token response from component "
                            << quote(component); /** \note Log used for BT */
            }

            LOG_ERROR() << "Number of heartbeats since system start = " << m_heartbeatCounter
                        << " with heartbeat timer = " << m_heartbeatPeriod.count()
                        << " ms"; /** \note Log used for BT */

            // Below DLT log is used for binary tests to verify if the alive supervision was properly running
            // before a SIGSTOP was sent to one of the alive supervision clients to force a heartbeat failure.
            // With the below DLT log we run the "good case" test together with the "failure case" test.
            if (m_heartbeatCounter > 0UL)
            {
                LOG_DEBUG() << "One or more heartbeats detected since system start"; /** \note Log used for BT */
            }
        }
    }
    break;

    default:
    {
        // Intentionally do nothing.
    }
    break;
    }
}

}  // namespace sh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

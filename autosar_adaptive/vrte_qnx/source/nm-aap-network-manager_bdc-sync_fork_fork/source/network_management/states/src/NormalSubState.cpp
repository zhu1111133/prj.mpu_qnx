//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
///@file NormalSubState.cpp
///@brief Normal operation state, substate in network mode
//=============================================================================

#include <NormalSubState.h>

namespace nm
{
void CNormalSubState::onEntry()
{
    if (!s_nmTimer.isValidId(m_networkModeTimer))
    {
        m_timerExpired     = false;
        m_networkModeTimer = s_nmTimer.registerTimer(
            m_timerName, NmTimerDuration(m_period), [this]() { onTimeOutExpiry(); }, true);
        m_timerInitialized = true;
    }
}
bool CNormalSubState::process(const bool)
{
    if (m_timerExpired)
    {
        return true;
    }
    return false;
}
void CNormalSubState::startMsgCycleTimer()
{
    if (!s_nmTimer.isValidId(m_networkModeTimer))
    {
        m_timerExpired     = false;
        m_networkModeTimer = s_nmTimer.registerTimer(
            m_timerName, NmTimerDuration(m_period), [this]() { onTimeOutExpiry(); }, true);
        m_timerInitialized = true;
        (void)s_nmTimer.startTimer(m_networkModeTimer);
    }
    else
    {
        if (!s_nmTimer.isRunning(m_networkModeTimer))
        {
            m_timerExpired = false;
            (void)s_nmTimer.startTimer(m_networkModeTimer);
        }
    }
}
void CNormalSubState::stopMsgCycleTimer()
{
    s_nmTimer.stopTimer(m_networkModeTimer);
    m_timerInitialized = false;
}
bool CNormalSubState::isMessageCycleTimerStarted() const
{
    return s_nmTimer.isRunning(m_networkModeTimer);
}
} // namespace nm

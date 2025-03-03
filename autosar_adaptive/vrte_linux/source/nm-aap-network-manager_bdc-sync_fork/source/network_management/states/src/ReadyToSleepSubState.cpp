//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ReadyToSleepSubState.h>

namespace nm
{
bool CReadyToSleepSubState::process(const bool f_messageAppears)
{
    if (f_messageAppears)
    {
        restartNmNetworkTimer();
        return false;
    }
    else
    {
        return m_timerExpired;
    }
}

void CReadyToSleepSubState::onMessageSent()
{
    restartNmNetworkTimer();
}

void CReadyToSleepSubState::restartNmNetworkTimer()
{
    if (!s_nmTimer.isValidId(m_networkModeTimer))
    {
        m_networkModeTimer = s_nmTimer.registerTimer(
            NM_NETWORK_TIMER_NAME, NmTimerDuration(m_period), [this]() { onTimeOutExpiry(); }, true);
        m_timerInitialized = true;
        static_cast<void>(s_nmTimer.startTimer(m_networkModeTimer));
    }
    else
    {
        if (!s_nmTimer.isRunning(m_networkModeTimer))
        {
            static_cast<void>(s_nmTimer.startTimer(m_networkModeTimer));
        }
        else
        {
            static_cast<void>(s_nmTimer.restartTimer(m_networkModeTimer));
        }
    }
    m_timerExpired = false;
}

} // namespace nm

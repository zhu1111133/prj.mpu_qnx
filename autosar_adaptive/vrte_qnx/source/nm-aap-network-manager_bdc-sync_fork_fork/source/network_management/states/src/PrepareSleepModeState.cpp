//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <LogManager.h>
#include <PrepareSleepModeState.h>

namespace nm
{
CPrepareSleepModeState::CPrepareSleepModeState(const double f_period)
    : CState{}, m_waitBusSleepPeriod(f_period), m_waitBusSleepExpired(false), m_waitBusSleepTimer(0U)
{
}

void CPrepareSleepModeState::initialize()
{
    // do nothing
}

void CPrepareSleepModeState::terminate()
{
    // do nothing
}

ENetworkMode CPrepareSleepModeState::onEntry(const bool)
{
    nm::s_logManager.getLogger()->LogInfo()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "entry to Prepare Bus Sleep Mode";
    m_waitBusSleepExpired = false;

    m_waitBusSleepTimer = s_nmTimer.registerTimer(
        NM_WBS_TIMER_NAME, NmTimerDuration(m_waitBusSleepPeriod), [this]() { onWaitBusExpiry(); }, false);
    static_cast<void>(s_nmTimer.startTimer(m_waitBusSleepTimer));
    if (m_waitBusSleepExpired)
    {
        return ENetworkMode::busSleep;
    }
    return ENetworkMode::prepareBusSleep;
}

ENetworkMode CPrepareSleepModeState::process(const bool f_networkRequested, const bool f_messageAppears)
{
    if (f_networkRequested || f_messageAppears)
    {
        if (!m_waitBusSleepExpired)
        {
            s_nmTimer.stopTimer(m_waitBusSleepTimer);
            m_waitBusSleepExpired = true;
        }
        return ENetworkMode::network;
    }
    else
    {
        if (m_waitBusSleepExpired)
        {
            return ENetworkMode::busSleep;
        }
        else
        {
            return ENetworkMode::prepareBusSleep;
        }
    }
}

void CPrepareSleepModeState::onNmMessageSent()
{
    // do nothing
}

void CPrepareSleepModeState::onNmPnRequestedStateUpdate(const bool)
{
    // do nothing
}
} // namespace nm

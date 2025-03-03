//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef READYTOSLEEPSUBSTATE_H_INCLUDED
#define READYTOSLEEPSUBSTATE_H_INCLUDED

#include <LogManager.h>
#include <SubState.h>

#define NM_NETWORK_TIMER_NAME "nmNetworkTimer"

namespace nm
{
/// @brief: Ready Sleep State
class CReadyToSleepSubState : public CSubState
{
public:
    using CSubState::CSubState;
    void onTimeOutExpiry() override
    {
        if ((!m_requestedState) && (!m_receivedNewMessage))
        {
            s_nmTimer.stopTimer(m_networkModeTimer);
            m_timerExpired     = true;
            m_timerInitialized = false;
        }
        else
        {
            nm::s_logManager.getLogger()->LogDebug()
                << CLogPrefix{__func__, __FILE__, __LINE__}
                << (ara::core::String("restarting timer { name: ") + NM_NETWORK_TIMER_NAME + " ,").c_str()
                << "id:" << m_networkModeTimer << "}";
        }
    }
    bool process(const bool f_messageAppears) override;
    void onMessageSent();

private:
    void restartNmNetworkTimer();
};
} // namespace nm

#endif

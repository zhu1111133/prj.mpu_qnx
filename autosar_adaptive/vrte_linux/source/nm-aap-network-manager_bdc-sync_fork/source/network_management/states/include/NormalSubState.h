//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NORMALSUBSTATE_H_INCLUDED
#define NORMALSUBSTATE_H_INCLUDED

#include <LogManager.h>
#include <NmMessage.h>
#include <SubState.h>

#define NM_CYCLIC_TIMER_NAME "nmMsgCyclicTimer"

namespace nm
{
/// @brief: Normal Operation State
class CNormalSubState : public CSubState
{
public:
    using CSubState::CSubState;
    CNormalSubState(const double f_period, CNmMessage& f_message)
        : CSubState(f_period, NM_CYCLIC_TIMER_NAME), m_nmMessage(f_message)
    {
    }
    /// Note that this function is not called when entering this state, contrary to its name.
    /// This function is used to register a timer.
    void onEntry() override;
    void onTimeOutExpiry() override
    {
        if (m_requestedState)
        {
            nm::s_logManager.getLogger()->LogDebug()
                << CLogPrefix{__func__, __FILE__, __LINE__}
                << (ara::core::String("restarting timer { name: ") + NM_CYCLIC_TIMER_NAME + " ,").c_str()
                << "id:" << m_networkModeTimer << "}";
            m_nmMessage.requestSendNmMessage();
        }
        else
        {
            m_timerExpired = true;
        }
    }
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    bool process(const bool) override;
    void startMsgCycleTimer();
    void stopMsgCycleTimer();
    bool isMessageCycleTimerStarted() const;

private:
    CNmMessage& m_nmMessage;
};
} // namespace nm

#endif

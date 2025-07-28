//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef REPEATMESSAGESUBSTATE_H_INCLUDED
#define REPEATMESSAGESUBSTATE_H_INCLUDED

#include <ImmediateNmMessageSender.h>
#include <NmMessage.h>
#include <SubState.h>
#define NM_RMS_TIMER_NAME "nmRepeatMessageTimer"

namespace nm
{
/// @brief: Repeat Message State
class CRepeatMsgSubState : public CSubState
{
public:
    using CSubState::CSubState;
    CRepeatMsgSubState(const double f_period,
                       const double f_nmImmediateNmCycleTime,
                       const uint32_t f_nmImmediateNmTransmissions,
                       CNmMessage& f_message)
        : CSubState(f_period),
          m_nmMessage(f_message),
          m_immediateNmMessageSender(f_nmImmediateNmCycleTime, f_nmImmediateNmTransmissions, f_message)
    {
    }
    void initialize();
    void terminate();
    /// Note that this function is not called when entering this state, contrary to its name.
    /// This function is used to start a timer.
    void onEntry() override;
    void onTimeOutExpiry() override
    {
        s_nmTimer.stopTimer(m_networkModeTimer);
        m_timerExpired = true;
    }
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    bool process(const bool) override;
    bool isImmediateSendingCompleted();
    uint32_t getImmediateSendCounts() const;

private:
    CNmMessage& m_nmMessage;
    CImmediateNmMessageSender m_immediateNmMessageSender;
};
} // namespace nm

#endif

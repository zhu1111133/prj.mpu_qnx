//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <RepeatMessageSubState.h>

namespace nm
{
void CRepeatMsgSubState::initialize()
{
    m_immediateNmMessageSender.startWaitingThread();
}
void CRepeatMsgSubState::terminate()
{
    m_immediateNmMessageSender.abortSendingMessage();
    m_immediateNmMessageSender.stopWaitingThread();
}
void CRepeatMsgSubState::onEntry()
{
    m_timerExpired = false;
    if (!s_nmTimer.isValidId(m_networkModeTimer))
    {
        m_networkModeTimer = s_nmTimer.registerTimer(
            NM_RMS_TIMER_NAME, NmTimerDuration(m_period), [this]() { onTimeOutExpiry(); }, false);
        (void)s_nmTimer.startTimer(m_networkModeTimer);
    }
    else
    {
        if (!s_nmTimer.isRunning(m_networkModeTimer))
        {
            (void)s_nmTimer.startTimer(m_networkModeTimer);
        }
        else
        {
            (void)s_nmTimer.restartTimer(m_networkModeTimer);
        }
    }

    m_nmMessage.requestSendNmMessage();
    m_immediateNmMessageSender.executeSendingMessage();
}
bool CRepeatMsgSubState::process(const bool)
{
    if (m_timerExpired)
    {
        if (m_immediateNmMessageSender.isSending())
        {
            m_immediateNmMessageSender.abortSendingMessage();
        }
        return true;
    }
    return false;
}
bool CRepeatMsgSubState::isImmediateSendingCompleted()
{
    return !m_immediateNmMessageSender.isSending();
}
uint32_t CRepeatMsgSubState::getImmediateSendCounts() const
{
    return m_immediateNmMessageSender.getSendCounts();
}
} // namespace nm

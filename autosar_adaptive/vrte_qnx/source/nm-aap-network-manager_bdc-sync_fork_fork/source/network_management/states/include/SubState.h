//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#ifndef SUBSTATE_H_INCLUDED
#define SUBSTATE_H_INCLUDED

#include <nm_timer.h>

namespace nm
{
/// @brief: SubState Interface
class CSubState
{
public:
    explicit CSubState(const double f_period, const ara::core::String& f_timerName = "")
        : m_requestedState(false),
          m_receivedNewMessage(false),
          m_timerExpired(false),
          m_timerInitialized(false),
          m_period(f_period),
          m_networkModeTimer(CNmTimer::m_nmTimerInvalidId),
          m_timerName(f_timerName)
    {
    }
    /// Performs timer processing upon transition to a Network mode internal state.
    /// Note that this function is not called when entering this state, contrary to its name.
    /// This function is used to start a timer.
    virtual void onEntry()
    {
        if (!m_timerInitialized)
        {
            m_timerExpired     = false;
            m_networkModeTimer = s_nmTimer.registerTimer(
                m_timerName, NmTimerDuration(m_period), [this]() { onTimeOutExpiry(); }, true);
            static_cast<void>(s_nmTimer.startTimer(m_networkModeTimer));
            m_timerInitialized = true;
        }
        else
        {
            static_cast<void>(s_nmTimer.restartTimer(m_networkModeTimer));
        }
    };
    /// Performs processing upon re-entry to current state.
    /// @param f_messageAppears Message received status
    /// @return True when timer is expired, otherwise False
    virtual bool process(const bool f_messageAppears) = 0;
    virtual void onTimeOutExpiry()                    = 0;
    virtual ~CSubState()                              = default;
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    // Flags used for timer control rather than keeping SM request.
    bool m_requestedState;
    bool m_receivedNewMessage;

protected:
    /* RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    CSubState(const CSubState&)            = default;
    CSubState(CSubState&&)                 = default;
    CSubState& operator=(const CSubState&) = default;
    CSubState& operator=(CSubState&&)      = default;

    /* RULECHECKER_comment(1, 5, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    bool m_timerExpired;
    bool m_timerInitialized;
    double m_period;
    uint16_t m_networkModeTimer;
    ara::core::String m_timerName;
};
} // namespace nm

#endif

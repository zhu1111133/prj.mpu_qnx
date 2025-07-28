//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef PREPARESLEEPMODESTATE_H_INCLUDED
#define PREPARESLEEPMODESTATE_H_INCLUDED

#include <State.h>
#include <nm_timer.h>

#define NM_WBS_TIMER_NAME "nmWaitBusSleepTimer"

namespace nm
{
/// @brief: Prepare Bus Sleep Mode
class CPrepareSleepModeState : public CState
{
public:
    void initialize() override;
    void terminate() override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    ENetworkMode onEntry(const bool) override;
    ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears) override;
    void onNmMessageSent() override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    void onNmPnRequestedStateUpdate(const bool) override;
    explicit CPrepareSleepModeState(const double f_period);

    // rule of five
    CPrepareSleepModeState()                                         = delete;
    ~CPrepareSleepModeState() override                               = default;
    CPrepareSleepModeState(const CPrepareSleepModeState&)            = delete;
    CPrepareSleepModeState(CPrepareSleepModeState&&)                 = delete;
    CPrepareSleepModeState& operator=(const CPrepareSleepModeState&) = delete;
    CPrepareSleepModeState& operator=(CPrepareSleepModeState&&)      = delete;

    void onWaitBusExpiry()
    {
        m_waitBusSleepExpired = true;
    }

protected:
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    double m_waitBusSleepPeriod;
    bool m_waitBusSleepExpired;
    uint16_t m_waitBusSleepTimer;
};
} // namespace nm

#endif

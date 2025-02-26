//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef SLEEPMODESTATE_H_INCLUDED
#define SLEEPMODESTATE_H_INCLUDED

#include <State.h>

namespace nm
{
/// @brief: Bus Sleep Mode
class CSleepModeState : public CState
{
public:
    void initialize() override;
    void terminate() override;
    ENetworkMode onEntry(const bool) override;
    ENetworkMode process(const bool f_networkRequested, const bool f_messageAppears) override;
    void onNmMessageSent() override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    void onNmPnRequestedStateUpdate(const bool) override;

    // rule of five
    CSleepModeState()                                  = default;
    ~CSleepModeState() override                        = default;
    CSleepModeState(const CSleepModeState&)            = delete;
    CSleepModeState(CSleepModeState&&)                 = delete;
    CSleepModeState& operator=(const CSleepModeState&) = delete;
    CSleepModeState& operator=(CSleepModeState&&)      = delete;
};
} // namespace nm

#endif

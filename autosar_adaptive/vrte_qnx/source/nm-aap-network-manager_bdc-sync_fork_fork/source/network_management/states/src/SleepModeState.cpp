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
#include <SleepModeState.h>

namespace nm
{
void CSleepModeState::initialize()
{
    // do nothing
}

void CSleepModeState::terminate()
{
    // do nothing
}

ENetworkMode CSleepModeState::onEntry(const bool)
{
    nm::s_logManager.getLogger()->LogInfo() << CLogPrefix{__func__, __FILE__, __LINE__} << "entry to Bus Sleep Mode";
    return ENetworkMode::busSleep;
}

ENetworkMode CSleepModeState::process(const bool f_networkRequested, const bool f_messageAppears)
{
    if (f_networkRequested || f_messageAppears)
    {
        return ENetworkMode::network;
    }
    else
    {
        return ENetworkMode::busSleep;
    }
}

void CSleepModeState::onNmMessageSent()
{
    // do nothing
}

void CSleepModeState::onNmPnRequestedStateUpdate(const bool)
{
    // do nothing
}
} // namespace nm

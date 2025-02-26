//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ModeFsm.h>

namespace nm
{
/* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since the argument will be modified by std::move()", false) */
CModeFsm::CModeFsm(FsmStatesArray f_states, const ENetworkMode f_initialState)
    : m_internalStates(std::move(f_states)), m_currentMode(f_initialState)
{
    static_cast<void>(m_internalStates[static_cast<size_t>(m_currentMode)]->onEntry(false));
}

void CModeFsm::initialize()
{
    for (const auto& state : m_internalStates)
    {
        state->initialize();
    }
}

void CModeFsm::terminate()
{
    for (const auto& state : m_internalStates)
    {
        state->terminate();
    }
}

void CModeFsm::process(const bool f_networkRequested, const bool f_messageCame)
{
    ENetworkMode newMode = m_internalStates[static_cast<size_t>(m_currentMode)]->process(f_networkRequested,
                                                                                         f_messageCame);
    while (newMode != m_currentMode)
    {
        changeState(newMode, f_networkRequested);
    }
}

void CModeFsm::changeState(ENetworkMode f_newMode, const bool f_networkRequested)
{
    if (f_newMode == ENetworkMode::size)
    {
        nm::s_logManager.getLogger()->LogError()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "ModeFsm : invalid mode set";
        return;
    }

    while (m_currentMode != f_newMode)
    {
        m_currentMode = f_newMode;
        f_newMode     = m_internalStates[static_cast<size_t>(m_currentMode)]->onEntry(f_networkRequested);
    }
}

void CModeFsm::onNmMessageSent()
{
    m_internalStates[static_cast<size_t>(m_currentMode)]->onNmMessageSent();
}

void CModeFsm::onNmPnRequestedStateUpdate(const bool f_requestedState)
{
    m_internalStates[static_cast<size_t>(m_currentMode)]->onNmPnRequestedStateUpdate(f_requestedState);
}
} // namespace nm

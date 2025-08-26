//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      StartupStateStarter.cpp
/// @brief     Declaration/Definition of StartupStateStarter
/// @author    baetz
//=============================================================================
#include "em/StartupStateStarter.hpp"

#include "em_base/ExecutionManagerBase.hpp"
#include "log/Debug.hpp"

namespace exm
{

namespace em
{

StartupStateStarter::StartupStateStarter(
    utils::Expectations& waitForStartup_, rep::ICriticalError& repRef)
    : IFuncGroupNotificator()
    , ITimeoutNotificator()
    , waitForStartup(waitForStartup_)
    , timeout(nullptr)
    , machineStateId(FuncGroupId::INVALID)
    , startupStateId(FuncGroupStateId::INVALID)
    , icriterror(repRef)
    , machineFGStartupErrorCause(bosch::vrte::exm::StateClientResult::OK)

{
    // Intentionally empty
}

StartupStateStarter::~StartupStateStarter()
{
    // Intentionally empty
}

StdReturnType StartupStateStarter::StartTransition(
    utils::ITimeoutServer& timeServer,
    fga::IFuncGroupUniqueIdTranslator& translator,
    IFuncGroup& fgm,
    uint32_t timeoutMs)
{
    StdReturnType result = StdReturnType::GENERAL_ERROR; //PRQA S 2981 #Removing this initialization will result in level 8 warning ID 4101
    if (nullptr == timeout)
    {
        result = timeServer.GetNew(&timeout);
        if (result != StdReturnType::OK)
        {
            return result;
        }
    }

    machineStateId = translator.GetFuncGroupId(FuncGroup::MachineFG);   //SWS_EM_01032
    if (FuncGroupId::INVALID == machineStateId)
    {
        log::Log(Severity::ERROR, "StartupStateStarter::StartTransition: Group 'MachineFG' not configured.");
        return StdReturnType::FATAL_ERROR;
    }

    startupStateId = translator.GetFuncGroupStateId(machineStateId, FuncGroupState::STARTUP);
    if (FuncGroupStateId::INVALID == startupStateId)
    {
        log::Log(Severity::ERROR, "StartupStateStarter::StartTransition: State 'Startup' not configured.");
        return StdReturnType::FATAL_ERROR;      // SWS_EM_02250
    }

    result = timeout->Start(timeoutMs, *this, nullptr);
    if (result != StdReturnType::OK)
    {
        return result;
    }

    result = fgm.SetState(machineStateId, startupStateId, *this);
    if (result != StdReturnType::OK)
    {
        return result;
    }

    return StdReturnType::OK;
}

void StartupStateStarter::FuncGroupStateChanged(
    const FuncGroupId& group, const FuncGroupStateId& state)
{

    log::Log(Severity::DEBUG, "StartupStateStarter::FuncGroupStateChanged: group=%d, state=%d",
        static_cast<Integer>(group), static_cast<Integer>(state));

    if (group != machineStateId)
    {
        log::Log(Severity::ERROR, 
            "StartupStateStarter::FuncGroupStateChanged: MachineState.Startup not reached, invalid "
            "group.");
        icriterror.report(exm::rep::ICriticalError::CriticalError::INVALID_STATE);
    }

    if (state != startupStateId)
    {
        log::Log(Severity::ERROR, 
            "StartupStateStarter::FuncGroupStateChanged: MachineState.Startup not reached, invalid "
            "state.");
        icriterror.report(exm::rep::ICriticalError::CriticalError::INVALID_STATE);
    }

    if (StdReturnType::OK != timeout->Cancel())
    {
        log::Log(Severity::ERROR, "StartupStateStarter::FuncGroupStateChanged: Canceling timeout failed.");
        icriterror.report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR);
    }

    if (StdReturnType::OK != waitForStartup.BroadcastOneCall())
    {
        log::Log(Severity::ERROR, 
            "StartupStateStarter::FuncGroupStateChanged: Unblocking StartEMUserMode failed.");
        icriterror.report(exm::rep::ICriticalError::CriticalError::INVALID_STATE);
    }
}
void StartupStateStarter::FuncGroupStateChanged(
        const FuncGroupId &group,
        const FuncGroupStateId &state,
        ::bosch::vrte::exm::StateClientResult& cause)
{
    log::Log(Severity::DEBUG, "StartupStateStarter::FuncGroupStateChanged: cause=%d", static_cast<Integer>(cause));

    if (group == machineStateId)
    {
        machineFGStartupErrorCause = cause;
    }
    FuncGroupStateChanged(group, state);
}

void StartupStateStarter::TimeoutNotification(void* const userData)
{
    // User data is not needed.
    (void)userData;

    log::Log(Severity::ERROR, 
        "StartupStateStarter::TimeoutNotification: MachineState.Startup not reached, timeout.");
    icriterror.report(exm::rep::ICriticalError::CriticalError::TIMEOUT);
}

StdReturnType StartupStateStarter::SetMachineFGStartupResult(IFuncGroup& fgm) const
{

    log::Log(Severity::DEBUG, "StartupStateStarter::SetMachineFGStartupResult: cause=%d", static_cast<Integer>(machineFGStartupErrorCause));
    if (FuncGroupId::INVALID == machineStateId)
    {
        log::Log(Severity::ERROR, "StartupStateStarter::SetMachineFGStartupResult: Group 'MachineFG' not configured.");
        return StdReturnType::FATAL_ERROR;
    }
    return fgm.SetMachineFGStartupResult(machineStateId, machineFGStartupErrorCause);
}

} // namespace em
} // namespace exm

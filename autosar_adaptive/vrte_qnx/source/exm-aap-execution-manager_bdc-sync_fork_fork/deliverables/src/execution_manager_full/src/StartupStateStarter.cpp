//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      StartupStateStarter.cpp
/// @brief     Declaration/Definition of StartupStateStarter
/// @author    baetz
//====================================================================================
#include "em/StartupStateStarter.hpp"

#include "em_base/ExecutionManagerBase.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"

namespace exm
{

namespace em
{

StartupStateStarter::StartupStateStarter(
        utils::Expectations& waitForStartup_, rep::ICriticalError& repRef, apl::IAppInstPropertiesAccessor& processAccessor_)
        : IFuncGroupNotificator(),
          ITimeoutNotificator(),
          waitForStartup(waitForStartup_),
          timeout(nullptr),
          machineStateId(FuncGroupId::INVALID),
          startupStateId(FuncGroupStateId::INVALID),
          icriterror(repRef),
          machineFGStartupErrorCause(bosch::vrte::exm::StateClientResult::OK),
          processAccessor(processAccessor_)
{
    // Intentionally empty
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType StartupStateStarter::StartTransition(
        utils::ITimeoutServer& timeServer, fga::IFuncGroupUniqueIdTranslator& translator, IFuncGroup& fgm, uint32_t timeoutMs)
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType result = StdReturnType::GENERAL_ERROR; // PRQA S 2981 #Removing this initialization will result in level 8 warning ID 4101
    if (nullptr == timeout)
    {
        result = timeServer.GetNew(timeout);
        if (result != StdReturnType::OK)
        {
            return result;
        }
    }

    pipc_sa::shmem::MappedPtr<const MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};

    if (machineFgDataMap.open() == pipc_sa::ReturnCode::kOk)
    {
        machineStateId = translator.GetFuncGroupId(machineFgDataMap->MachineFG); // SWS_EM_01032

        if (FuncGroupId::INVALID == machineStateId)
        {
            log::Log(Severity::ERROR, "StartupStateStarter::StartTransition: Group 'MachineFG' not configured.");
            return StdReturnType::FATAL_ERROR;
        }

        startupStateId = translator.GetFuncGroupStateId(machineStateId, machineFgDataMap->StartupState);
        if (FuncGroupStateId::INVALID == startupStateId)
        {
            log::Log(Severity::ERROR, "StartupStateStarter::StartTransition: State 'Startup' not configured.");
            return StdReturnType::FATAL_ERROR; // SWS_EM_02250
        }
    }
    else
    {
        log::Log(Severity::ERROR, "StartupStateStarter::StartTransition() -Not able to open the MachineFGData");
        return StdReturnType::GENERAL_ERROR;
    }

    result = fgm.SetAppPropertiesAccessor(processAccessor, machineStateId, translator);
    if (result != StdReturnType::OK)
    {
        return result;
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

void StartupStateStarter::FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state)
{
    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "StartupStateStarter::FuncGroupStateChanged: group= %d, state= %d", static_cast<Integer>(group), static_cast<Integer>(state)));

    log::Log(Severity::DEBUG, log_message.AsStr());

    if (group != machineStateId)
    {
        log::Log(
                Severity::ERROR,
                "StartupStateStarter::FuncGroupStateChanged: MachineState.Startup not reached, invalid "
                "group.");
        icriterror.report(exm::rep::ICriticalError::CriticalError::INVALID_STATE);
    }

    if (state != startupStateId)
    {
        log::Log(
                Severity::ERROR,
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
        log::Log(Severity::ERROR, "StartupStateStarter::FuncGroupStateChanged: Unblocking StartEMUserMode failed.");
        icriterror.report(exm::rep::ICriticalError::CriticalError::INVALID_STATE);
    }
}
void StartupStateStarter::FuncGroupStateChanged(
        const FuncGroupId group, const FuncGroupStateId state, ::bosch::vrte::exm::StateClientResult& cause)
{
    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "StartupStateStarter::FuncGroupStateChanged: cause=%d", static_cast<Integer>(cause)));

    log::Log(Severity::ERROR, log_message.AsStr());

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

    log::Log(Severity::ERROR, "StartupStateStarter::TimeoutNotification: MachineState.Startup not reached, timeout.");
    icriterror.report(exm::rep::ICriticalError::CriticalError::TIMEOUT);
}

StdReturnType StartupStateStarter::SetMachineFGStartupResult(IFuncGroup& fgm) const
{
    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "StartupStateStarter::SetMachineFGStartupResult: cause=%d", static_cast<Integer>(machineFGStartupErrorCause)));

    log::Log(Severity::DEBUG, log_message.AsStr());
    if (FuncGroupId::INVALID == machineStateId)
    {
        log::Log(Severity::DEBUG, "StartupStateStarter::SetMachineFGStartupResult: Group 'MachineFG' not configured.");
        return StdReturnType::FATAL_ERROR;
    }
    return fgm.SetMachineFGStartupResult(machineStateId, machineFGStartupErrorCause);
}

} // namespace em
} // namespace exm

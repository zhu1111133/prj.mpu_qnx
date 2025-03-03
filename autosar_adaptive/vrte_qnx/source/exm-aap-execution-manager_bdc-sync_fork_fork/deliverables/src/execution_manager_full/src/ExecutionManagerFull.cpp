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
/// @file      ExecutionManagerFull.cpp
/// @brief     Declaration/Definition of ExecutionManagerFull
/// @author    Bastian Baetz
//====================================================================================

#include "utils/c/ctype.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include "config/Loader.hpp"
#include "em/ExecutionManagerFull.hpp"

#include "mfe/DependencyVerifier.hpp"
#include "utils/EnVariables.hpp"

namespace exm
{
namespace em
{

const char* ExecutionManagerFull::helpMessageExtension =
        "   -t <xxxx>   Maximum time until completion of the initial startup state (in ms). \n\n";

ExecutionManagerFull::ExecutionManagerFull(utils::ITimeoutServer& timeoutServer) noexcept
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        : ExecutionManagerBase(timeoutServer),
          fgmObj(mfeObject, apwObject, repObject),
          msmObj(),
          fgctrlObj(fgmObj, mfeObject, msmObj, repObject, mfeObject),
          waitForStartup(),
          startupStarter(waitForStartup, repObject, mfeObject)
#ifdef __UCM_TRIGGER__
          ,
          ucmTgrRecv(mfeObject)
#endif
          ,
          timeoutValue(0U)
{
    static_cast<void>(apwObject);
    static_cast<void>(msmObj);
    static_cast<void>(repObject);
    static_cast<void>(mfeObject);
}
// TODO: candidate for removal
/* RULECHECKER_comment(2, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
// coverity[autosar_cpp14_a0_1_3_violation] This function is required for test.
StdReturnType ExecutionManagerFull::PipesForRole(
        em::IEarlyAppAccessor& earlyAppAccess,
        fds::FileDescriptorServer& fdsRef,
        utils::AppRole role,
        utils::Pipe& rxPipe,
        const char* rxPipeName,
        utils::Pipe& txPipe,
        const char* txPipeName)
{
    AppInstIds appInstIds;
    if (earlyAppAccess.GetListOfAppByRole(role, appInstIds) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "PipesForRole(): Error while calling GetListOfAppByRole()");
        return StdReturnType::FATAL_ERROR;
    }
    // For the moment, we only support one application per role
    if (appInstIds.size() > 1U)
    {
        log::Log(Severity::ERROR, "PipesForRole(): multiple applications have same role");
        return StdReturnType::FATAL_ERROR;
    }
    if (appInstIds.size() == 0U)
    {
        log::Log(Severity::DEBUG, "PipesForRole(): role not found");
        return StdReturnType::NOT_APPLICABLE;
    }
    if (fdsRef.GetNewPipe(rxPipe, appInstIds[0U], fds::IFileDescriptor::PipeInheritance::WRITE_END, rxPipeName) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "PipesForRole(): RxPipe creation failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (fdsRef.GetNewPipe(txPipe, appInstIds[0U], fds::IFileDescriptor::PipeInheritance::READ_END, txPipeName) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "PipesForRole(): TxPipe creation failed");
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ExecutionManagerFull::ConfigurePipes(bool& skipFgCtrl)
{
    if (skipFgCtrl)
    {
        log::Log(Severity::INFO, "No state manager found. Continue.");
    }

    static_cast<void>(mfeObject);
    static_cast<void>(fdsObject);
    return StdReturnType::OK;
}

StdReturnType ExecutionManagerFull::StartServices(const bool skipFgCtrl)
{
    TRY_MSG(waitForStartup.IncrementExpectationsBy(1), "not possible to increment the startup expectation");

    if (!skipFgCtrl)
    {
        log::Log(Severity::DEBUG, "ExecutionManagerFull::StartServices(): call StartFgctrl.");
        TRY_MSG(StartFgctrl(), "fgctrl start failed");
    }

    TRY_MSG(startupStarter.StartTransition(toutserver, mfeObject, fgmObj, timeoutValue), "StartupStateStarter StartTransition failed.");
    TRY_MSG(waitForStartup.StartWaiting(2U * timeoutValue, nullptr), "waitForStartup.StartWaiting() failed");
    TRY_MSG(startupStarter.SetMachineFGStartupResult(fgmObj), "startupStarter.SetMachineFGStartupResult() failed");
    log::Log(Severity::INFO, "Initialization completed: Now waiting for /FunctionGroups/MachineFG/Startup to be reached");

    return StdReturnType::OK;
}

#ifdef __UCM_TRIGGER__
StdReturnType ExecutionManagerFull::UcmTrigger()
{
    return ucmTgrRecv.PollUcmMsgQueue();
}
#endif

StdReturnType ExecutionManagerFull::StartEMUserMode()
{
    if (0U == timeoutValue)
    {
        log::Log(Severity::ERROR, "timeout value is 0");
        return StdReturnType::INVALID_ARGUMENTS;
    }

    config::Loader configLoader(mfeObject);
    const StdReturnType result = configLoader.Configure();
    if (StdReturnType::OK != result)
    {
        log::Log(Severity::DEBUG, "configLoader.Configure() failed");
        return result;
    }

// UCM Trigger.
#ifdef __UCM_TRIGGER__
    TRY_MSG(UcmTrigger(), "Failed to handle ucm request.");
#endif

    mfe::DependencyVerifier verfier(mfeObject);
    TRY_MSG(verfier.Verify(), "There are circular dependencies, which is not valid.");

    bool skipFgCtrl = false;

    TRY_MSG(ConfigurePipes(skipFgCtrl), "ConfigurePipes() failed");
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    TRY_MSG(StartServices(skipFgCtrl), "StartServices() failed");

    return StdReturnType::OK;
}

StdReturnType ExecutionManagerFull::CancelEMUserMode()
{
    fgctrlObj.Cancel();

#ifdef __UCM_TRIGGER__
    StdReturnType state = ucmTgrRecv.cancel();
    if (state != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "ucmTgrRecv cancle failed");
        return state;
    }
#endif

    return StdReturnType::OK;
}

StdReturnType ExecutionManagerFull::JoinEMUserMode()
{
    StdReturnType ret = StdReturnType::OK;
    if (fgctrlObj.Join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "fgctrl join failed");
        ret = StdReturnType::GENERAL_ERROR;
    }

#ifdef __UCM_TRIGGER__
    if (ucmTgrRecv.Join() != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "ucmTgrRecv join failed");
        ret = StdReturnType::GENERAL_ERROR;
    }
#endif

    return ret;
}

StdReturnType ExecutionManagerFull::ParseMoreArguments(const Integer selection)
{
    StdReturnType retVal = StdReturnType::OK;

    switch (selection)
    {
        // -t: Timeout value for startup state initialisation
        case static_cast<Integer>('t'):
        {
            utils::String<MAX_NUMBER_OF_DIGIT_IN_A_U32INT> timeout_str;
            TRY(timeout_str.TrySetNonEmptyStr(optarg));
            Long timeout_long = 0;
            TRY(timeout_str.ToLong(timeout_long));

            if ((timeout_long > 0) && (timeout_long < INT32_MAX))
            {
                timeoutValue = static_cast<uint32_t>(timeout_long);
            }
            else
            {
                retVal = StdReturnType::INVALID_ARGUMENTS;
            }
            break;
        }

        case -1:
        {
            // Having finished parsing args without setting timeout values is an error.
            if (0U == timeoutValue)
            {
                retVal = StdReturnType::INVALID_ARGUMENTS;
            }
            break;
        }

        default:
        {
            // Set a flag to display the help-message
            retVal = StdReturnType::INVALID_ARGUMENTS;
            break;
        }
    }
    return retVal;
}

const char* ExecutionManagerFull::GetSubclassHelpMessage()
{
    return helpMessageExtension;
}

StdReturnType ExecutionManagerFull::ExtendOptString(OptString& opt_string)
{
    const char* const opt_str = "t:";
    return opt_string.TryAppendStr(opt_str);
}

StdReturnType ExecutionManagerFull::StartFgctrl()
{
    if (fgctrlObj.StartWaitingForRequests()
        != StdReturnType::OK) // PRQA S 3840, 4127 #No of Descriptor pairs is passed as parameter to guarantee proper array operation
    {                         // 4127 #No explicit check required for arguments as already performing check on return value
        log::Log(Severity::ERROR, "StartFgctrl(): not able to start fgctrl");
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

} // namespace em
} // namespace exm

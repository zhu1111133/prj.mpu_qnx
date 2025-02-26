//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ExecutionManagerFull.cpp
/// @brief     Declaration/Definition of ExecutionManagerFull
/// @author    Bastian Baetz
//=============================================================================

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

const char* ExecutionManagerFull::helpMessageExtension
    = "   -t <xxxx>   Maximum time until completion of the initial startup state (in ms). \n\n";

const char* ExecutionManagerFull::optStringExtension = "t:";


ExecutionManagerFull::ExecutionManagerFull(utils::ITimeoutServer& timeoutServer)
    : ExecutionManagerBase(timeoutServer)
    , fgmObj(mfeObject, apwObject, repObject)
    , msmObj()
    , fgctrlObj(fgmObj, mfeObject, msmObj, repObject, mfeObject)
    , waitForStartup()
    , startupStarter(waitForStartup, repObject)
#ifdef __UCM_TRIGGER__
    , ucmTgrRecv(mfeObject)
#endif
    , timeoutValue(0U)
{
    static_cast<void>(apwObject);
    static_cast<void>(msmObj);
    static_cast<void>(repObject);
    static_cast<void>(mfeObject);
}

ExecutionManagerFull::~ExecutionManagerFull() 
{

}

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
    if (fdsRef.GetNewPipe(rxPipe, appInstIds[0U], fds::IFileDescriptor::PipeInheritance::WRITE_END, rxPipeName)
        != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "PipesForRole(): RxPipe creation failed");
        return StdReturnType::FATAL_ERROR;
    }
    if (fdsRef.GetNewPipe(txPipe, appInstIds[0U], fds::IFileDescriptor::PipeInheritance::READ_END, txPipeName)
        != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "PipesForRole(): TxPipe creation failed");
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ExecutionManagerFull::ConfigurePipesOfFgCtrl(
    mfe::ManifestFrontEnd& mfeRef,
    fds::FileDescriptorServer& fdsRef,
    utils::Pipe& RxPipe,
    utils::Pipe& TxPipe,
    utils::Pipe& internalPipe)
{
    TRY(PipesForRole(
        mfeRef,
        fdsRef,
        utils::AppRole(utils::AppRole::SM),
        RxPipe,
        utils::CLIENT_SEND_PIPE_ENV_VAR,
        TxPipe,
        utils::CLIENT_RECEIVE_PIPE_ENV_VAR));

    if (fdsRef.GetNewPipe(internalPipe) != StdReturnType::OK)
    {
        log::Log(Severity::ERROR, "StartFgctrl(): internalPipe creation failed");
        return StdReturnType::FATAL_ERROR;
    }
    return StdReturnType::OK;
}

StdReturnType ExecutionManagerFull::ConfigurePipes(
    utils::Pipe& fgCtrlRxPipe,
    utils::Pipe& fgCtrlTxPipe,
    utils::Pipe& fgCtrlInternalPipe,
    bool& skipFgCtrl)
{
    auto ret = ConfigurePipesOfFgCtrl(mfeObject, fdsObject, fgCtrlRxPipe, fgCtrlTxPipe, fgCtrlInternalPipe);
    skipFgCtrl = (StdReturnType::NOT_APPLICABLE == ret);
    if (skipFgCtrl)
    {
        log::Log(Severity::INFO, "No state manager found. Continue.");
        ret = StdReturnType::OK;
    }
    TRY_MSG(ret, "ConfigurePipesOfFgCtrl() failed");

    static_cast<void>(mfeObject);
    static_cast<void>(fdsObject);
    static_cast<void>(fgCtrlRxPipe);
    static_cast<void>(fgCtrlTxPipe);
    static_cast<void>(fgCtrlInternalPipe);
    return StdReturnType::OK;
}

StdReturnType ExecutionManagerFull::StartServices(
    const utils::Pipe& fgCtrlRxPipe,
    const utils::Pipe& fgCtrlTxPipe,
    const utils::Pipe& fgCtrlInternalPipe,
    const bool skipFgCtrl)
{
    TRY_MSG(waitForStartup.IncrementExpectationsBy(1), "not possible to increment the startup expectation");
    TRY_MSG(startupStarter.StartTransition(toutserver, mfeObject, fgmObj, timeoutValue), "StartupStateStarter StartTranstion failed.");

    // It is ok to start the function group controller only now. The state client pipes are already initialized and will buffer intermediate requests.
    if (!skipFgCtrl)
    {
        log::Log(Severity::DEBUG, "ExecutionManagerFull::StartServices(): call StartFgctrl.");
        TRY_MSG(StartFgctrl(fgCtrlRxPipe, fgCtrlTxPipe, fgCtrlInternalPipe), "fgctrl start failed");
    }

    TRY_MSG(waitForStartup.StartWaiting(2U * timeoutValue, nullptr), "waitForStartup.StartWaiting() failed");
    TRY_MSG(startupStarter.SetMachineFGStartupResult(fgmObj), "startupStarter.SetMachineFGStartupResult() failed");
    log::Log(Severity::INFO, "Initialization completed: Now waiting for MachineFG:Startup to be reached");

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
    TRY_MSG(configLoader.Configure(), "configLoader.Configure() failed");

    //UCM Trigger.
    #ifdef __UCM_TRIGGER__
    TRY_MSG(UcmTrigger(),"Failed to handle ucm request.");
    #endif

    mfe::DependencyVerifier verfier(mfeObject);
    TRY_MSG(verfier.Verify(), "There are circular dependencies, which is not valid.");

    bool skipFgCtrl = false;
    utils::Pipe fgCtrlRxPipe;
    utils::Pipe fgCtrlTxPipe;
    utils::Pipe fgCtrlInternalPipe;

    TRY_MSG(ConfigurePipes(fgCtrlRxPipe, fgCtrlTxPipe, fgCtrlInternalPipe, skipFgCtrl), "ConfigurePipes() failed");
    TRY_MSG(StartServices(fgCtrlRxPipe, fgCtrlTxPipe, fgCtrlInternalPipe, skipFgCtrl), "StartServices() failed");

    return StdReturnType::OK;
}

StdReturnType ExecutionManagerFull::CancelEMUserMode()
{
    fgctrlObj.Cancel();

#ifdef __UCM_TRIGGER__
    StdReturnType state = ucmTgrRecv.cancel();
    if(state!= StdReturnType::OK)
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
    if(ucmTgrRecv.Join() != StdReturnType::OK)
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

const char* ExecutionManagerFull::GetSubclassHelpMessage() { return helpMessageExtension; }

StdReturnType ExecutionManagerFull::ExtendOptString(OptString& opt_string)
{
    const char* const opt_str = "t:";
    return opt_string.TryAppendStr(opt_str);
}

StdReturnType ExecutionManagerFull::StartFgctrl(
    const utils::Pipe& RxPipe, const utils::Pipe& TxPipe, const utils::Pipe& internalPipe)
{
    FileDesc fdPairs[2]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++ STL
                         // library

    fdPairs[0] = RxPipe.read_fd;
    fdPairs[1] = TxPipe.write_fd;

    if (fgctrlObj.StartWaitingForRequests(fdPairs, 1U, internalPipe) != StdReturnType::OK) //PRQA S 3840, 4127 #No of Descriptor pairs is passed as parameter to guarantee proper array operation
    {                                                                           //4127 #No explicit check required for arguments as already performing check on return value
        log::Log(Severity::ERROR, "StartFgctrl(): not able to start fgctrl");
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

} // namespace em
} // namespace exm

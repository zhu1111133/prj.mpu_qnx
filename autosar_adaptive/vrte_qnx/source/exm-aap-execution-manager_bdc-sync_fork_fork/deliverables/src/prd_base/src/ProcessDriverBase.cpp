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

/// @file        ProcessDriverBase.cpp
/// @brief       Base class that tracks the termination and internal state of process. Contains
/// class implementation ProcessDriverBase.
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Jayanta

#include <unistd.h>
#include <spawn.h>
#include <sys/wait.h>

#include "utils/c/errno.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include "utils/c/time.hpp"   //wrapper to prevent direct inclusion of libc headers
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers
#include "utils/c/stdio.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/limits.hpp" //wrapper to prevent direct inclusion of libc headers
#include "utils/c/signal.hpp" //wrapper to prevent direct inclusion of libc headers

#include "prd_base/IExecInfo.hpp"
#include "prd_base/ProcessDriverBase.hpp"
#include "prd_base/ProcessDriverConfig.hpp"
#include "utils/Time.hpp"
#include "log/Debug.hpp"
#include "ara/core/string.h"
#include "UnrecoverableStateAccessor.hpp"
#include "utils/AppRole.hpp"
#include "log/ILog.hpp"

namespace exm
{
namespace prd
{
/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
ProcessDriverBase::ProcessDriverBase(
        rep::ICriticalError& repRef,
        fds::IProcessFd& procFd,
        fds::IFileDescriptor& fdGetter,
        IExecInstanceStaticDataAccessor& stat,
        IResourceGroupStaticDataAccessor& resGrpstat)
        : IExecutor(),
          IThread(),
          thterm(),
          execinfo(),
          // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
          stateReporter(repRef, fdGetter),
          iprocfd(procFd),
          istatDataAccessor(stat),
          iresGrpstatDataAccessor(resGrpstat),
          cancelTerminationTracking(false),
          iexecinfo(&execinfo),
          chdir_guard(),
          secpol(nullptr),
          exm_sched_param(),
          exm_credentials(), // PRQA S 2966 # All elements are initialized
          icriterror(repRef),
          iprocess(nullptr),
          retThread(StdReturnType::OK)
{
    // left empty
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType ProcessDriverBase::get_parameters(
        spawn_param& spawn_parameters, utils::ProcessStaticAttributes& staticAttr, ListEnvVariablesAndArguments& listEnvAndArg)
{
    if (StdReturnType::OK != fill_spawn_param(spawn_parameters, staticAttr, listEnvAndArg))
    {
        log::Log(Severity::ERROR, "fill_spawn_param failed");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

/* RULECHECKER_comment(1, 2, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType ProcessDriverBase::fill_spawn_param(
        spawn_param& spawn_parameters, utils::ProcessStaticAttributes& attr, ListEnvVariablesAndArguments& listEnvAndArg)
{
    if (StdReturnType::OK != istatDataAccessor.GetProcessStaticAttributes(spawn_parameters.appId, attr, listEnvAndArg))
    {
        log::Log(Severity::ERROR, "GetProcessStaticAttributes failed");
        return StdReturnType::GENERAL_ERROR;
    }

    // improve return value handling.
    static_cast<void>(spawn_parameters.execPath.TrySetNonEmptyStr(attr.execPath.AsStr()));

    // improve return value handling.
    static_cast<void>(spawn_parameters.execCwd.TrySetNonEmptyStr(attr.execCwd.AsStr()));

    if (attr.argvCount > 0U)
    {
        spawn_parameters.execArgv = attr.execArgv;
    }

    if (attr.envCount > 0U)
    {
        spawn_parameters.execEnvVars = attr.execEnvVars;
    }

    spawn_parameters.envCount = attr.envCount;

    spawn_parameters.instattr = attr.execInstAttrinfo;

    return StdReturnType::OK;
}

/// @brief Get the scheduling parameters of the Execution Manager
///  @brief to be used as default parameters for Processes which do not have an explicit scheduling set
/// @param      none
/// @return   StdReturnType::OK if all conditions pass, else return error and exit scope
StdReturnType ProcessDriverBase::getSchedulingParams()
{
    exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
    unrecoverableStateAccessor.Open();
    /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
    sched_param sched_prio;
    Integer const schedulingPolicy = sched_getscheduler(0);
    if (-1 == schedulingPolicy)
    {
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
        return StdReturnType::GENERAL_ERROR;
    }
    if (0 != sched_getparam(0, &sched_prio))
    {
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
        return StdReturnType::GENERAL_ERROR;
    }
    if (!exm_sched_param.isValidSchedulingParameters(schedulingPolicy, sched_prio.sched_priority))
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    exm_sched_param.Set_SchedulingParameters(schedulingPolicy, sched_prio.sched_priority);

    return StdReturnType::OK;
}

/// @brief creates the thread threadTrackTermination()
/// @param      proc = pointer to IProcess interface
/// @param      secpol_ = pointer to utils::ISecurityPolicy interface
/// @return     OK = initialization success, else an error occured
// clang-format off
// This heap allocation occurs in the startup phase of exm-daemon therefore is accepted because it happens before MachineFG startup.
// clang-format on
StdReturnType ProcessDriverBase::start(exm::apl::IProcess* proc, utils::ISecurityPolicy* secpol_)
{
    exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
    unrecoverableStateAccessor.Open();
    if (sysconf(_SC_NGROUPS_MAX) < static_cast<Longint>(EXM_MAX_SUPPLEMENTARY_GROUPS))
    {
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
        return StdReturnType::GENERAL_ERROR;
    }

    gid_t glist[EXM_MAX_SUPPLEMENTARY_GROUPS]; // PRQA S 2410 # Array needed, as ExM is not
                                               // allowed to use the C++ STL library

    Integer const ngroups = getgroups(
            static_cast<Integer>(EXM_MAX_SUPPLEMENTARY_GROUPS), glist); // PRQA S 3840,4127 #EXM_MAX_SUPPLEMENTARY_GROUPS (list size) is
                                                                        // passed as a parameter to guarantee proper array operation
    if (ngroups < 0)
    {
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(exm_credentials.setCredentials(getuid(), getgid(), ngroups, glist),
            "Setting credentials - uid,gid failed"); // PRQA S 3840 #ngroups (list size) is passed as a parameter to guarantee proper array
                                                     // operation
    if (nullptr == proc)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    TRY_MSG(getSchedulingParams(), "Not possible to get EM scheduling parameters");

    iprocess = proc;
    secpol = secpol_;

    TRY_MSG(initResourceGroups(), "ProcessDriverBase::start() - not able to init ResourceGroups");

    char const* const name = "EM_ProcDriverBase";
    if (thterm.create(*this, name) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else if (stateReporter.Start(proc) != StdReturnType::OK)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // Nothing to do
    }

    return StdReturnType::OK;
}

/// @brief  Joins all the threads created by ProcessDriver
/// @return OK = thread join success
/// @return GENERAL_ERROR = thread join failed
StdReturnType ProcessDriverBase::join()
{
    StdReturnType ret = StdReturnType::OK;

    if (thterm.join() != StdReturnType::OK)
    {
        ret = StdReturnType::GENERAL_ERROR;
    }

    cancelTerminationTracking.store(false);

    if (stateReporter.Join() != StdReturnType::OK)
    {
        ret = StdReturnType::GENERAL_ERROR;
    }

    return ret;
}

/// @brief      Cancel all the threads created by ProcessDriver.
/// @return     OK = all threads were cancelled successfully
/// @return     FATAL_ERROR = some threads could not be cancelled
/// @attention  ProcessDriver can be cancelled only when there are no spawned process by ExM
StdReturnType ProcessDriverBase::cancel()
{
    StdReturnType ret = StdReturnType::OK;

    // check if start() was called already
    if (nullptr != iprocess)
    {
        cancelTerminationTracking.store(true);
    }
    else
    {
        ret = StdReturnType::FATAL_ERROR;
    }

    if (stateReporter.Cancel() != StdReturnType::OK)
    {
        ret = StdReturnType::FATAL_ERROR;
    }

    return ret;
}

/// @brief the thread should be created only after start() is called
///    - this function calls waitid()
///    - depending upon the returned result, do either of the following:
///      - call terminated() with SUCCESS status when an instance terminates without error
///      - call terminated() with FAILURE status when an instance terminates with some error
///      - call critical error when any problem occurs during tracking
void ProcessDriverBase::routine()
{
    // the thread should be created only after start()
    if (nullptr == iprocess)
    {
        log::Log(Severity::ERROR, "threadTrackTermination() - invalid parameter");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        retThread = StdReturnType::GENERAL_ERROR;
        return;
    }

    AppInstId appid = AppInstId::INVALID;
    const utils::Time t(INTCHILDPOLLING);

    while (!cancelTerminationTracking.load())
    {
        /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
        siginfo_t info;

#ifdef __QNX__
        id_t id = 0;
#else
        id_t id = 0U;
#endif
        if (waitid(P_ALL, id, &info, WEXITED) == -1)
        {
            /* check if any ExM started instance is currently running.
             * If none, retry tracking after some time */
            if (ECHILD == errno) // PRQA S 3224 # errno is set in case of an error, see also POSIX specification of waitid().
            {
                if (StdReturnType::OK != t.RelativeSleep())
                {
                    exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
                    unrecoverableStateAccessor.Open();
                    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
                    unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
                    log::Log(Severity::ERROR, "threadTrackTermination() - error while sleeping");
                    icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                    retThread = StdReturnType::FATAL_ERROR;
                    return;
                }
            }
            else
            {
                exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
                unrecoverableStateAccessor.Open();
                // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
                unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
                log::Log(Severity::ERROR, "threadTrackTermination() - waitid error");
                icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                retThread = StdReturnType::FATAL_ERROR;
                return;
            }
            continue;
        }
        else
        {
            if (SIGCHLD != info.si_signo)
            {
                exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
                unrecoverableStateAccessor.Open();
                // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
                unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
                log::Log(Severity::ERROR, "threadTrackTermination() - (SIGCHLD != info.si_signo)");
                icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                continue;
            }
            else
            {
                if ((static_cast<int32_t>(CLD_STOPPED) == info.si_code) || (static_cast<int32_t>(CLD_CONTINUED) == info.si_code))
                {
                    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
                    exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
                    unrecoverableStateAccessor.Open();
                    unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
                    log::Log(
                            Severity::ERROR,
                            "threadTrackTermination() - (CLD_STOPPED == info.si_code || CLD_CONTINUED "
                            "== info.si_code)");
                    icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                    continue;
                }
                else
                {
                    /* process has terminated */
                    //[SWS_EM_01006]
                    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
                    handleTermination(info, appid);
                    static_cast<void>(info);
                    static_cast<void>(appid);
                    (void)appid;
                }
            }
        }
    }
}

void ProcessDriverBase::handleTermination(siginfo_t& info, AppInstId& appid)
{
    if (nullptr == iexecinfo)
    {
        return;
    }
    appid = iexecinfo->getAppId(info.si_pid);
    if (appid == AppInstId::INVALID)
    {
        log::Log(Severity::ERROR, "threadTrackTermination() - invalid appid");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return;
    }

    /* fetch the isReporting flag */
    utils::ApplicationInfo appInfo;
    if (StdReturnType::OK != istatDataAccessor.GetAppInfo(appid, appInfo))
    {
        log::Log(Severity::ERROR, "threadTrackTermination() - Could not get app info");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return;
    }

    apl::IProcess::AppTermState term_state =
            apl::IProcess::AppTermState::TERM_FAILURE; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
    // level 8 warning( PRQA 4101) will be introduced
    // On receipt of SIGTERM, a process simply commences the actual termination (goes to Terminating state).
    // The process indicates completion of the Terminating state by termination with exit status 0 (EXIT_SUCCESS).
    // When a process terminates itself, it too exits with status 0 (EXIT_SUCCESS).
    if (EXIT_SUCCESS == info.si_status)
    {
        term_state = apl::IProcess::AppTermState::TERM_SUCCESS;
    }
    else if (SIGTERM == info.si_status)
    {
        term_state = apl::IProcess::AppTermState::TERM_SUCCESS;
    }
    else
    {
        // Any kind of unhandled signal will result in an Unexpected Termination
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "ProcessDriverBase::handleTermination - Unexpected termination for process with appId = %d", static_cast<Integer>(appid)));

        log::Log(Severity::WARN, log_message.AsStr());
        if (appInfo.role == utils::ApplicationInfo::Role::SM)
        {
            log::Log(
                    Severity::ERROR,
                    "ProcessDriverBase::handleTermination -SetUnrecoverableState(psc::ProcessStateClientErrc::kNoStateManagement");
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoStateManagement);
        }
        term_state = apl::IProcess::AppTermState::TERM_FAILURE;
    }

    if (StdReturnType::OK != iexecinfo->resetPid(appid))
    {
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
        log::Log(Severity::ERROR, "threadTrackTermination() - resetPid() failed");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
    }
    else if (StdReturnType::OK != stateReporter.DirectReportState(appid, StateNotification::Type::TERMINATED, term_state, info))
    {
        log::Log(Severity::ERROR, "threadTrackTermination() - DirectReportState() failed");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
    }
    else
    {
        // Nothing to do
    }
}

StdReturnType ProcessDriverBase::sendSignal(const AppInstId appId, Integer signo, const bool isReporting)
{
    (void)isReporting;

    if (appId == AppInstId::INVALID)
    {
        exm::log::MessageString log_message;
        static_cast<void>(
                log_message.TryPrintIntoAsFarAsPossible("sendSignal() - Invalid parameters for appId=%ld", static_cast<int32_t>(appId)));

        exm::log::Log(Severity::ERROR, log_message.AsStr());
        return StdReturnType::INVALID_ARGUMENTS;
    }

    pid_t pid = 0;
    const StdReturnType rv = iexecinfo->getPid(appId, pid);
    if (StdReturnType::OK == rv)
    {
        if (0 != kill(pid, signo))
        {
            /* when terminate() call is made to an application which is already terminated, no error
             * should be reported. The direct way to know this is by getting the current state. But the
             * decision was to not let the get_state() interface spread to many sub-components. so a
             * workaround is to use ESRCH.
             */
            if (errno != ESRCH) // PRQA S 3224 #errno ESRCH is checked for validating the case when terminate call is made to an app which
                                // is already terminated.
            {
                exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
                unrecoverableStateAccessor.Open();
                unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

                exm::log::MessageString log_message;
                static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                        "sendSignal() - not able to retrieve pid for appId=%ld, errno=%s", static_cast<int32_t>(appId), strerror(errno)));

                exm::log::Log(exm::Severity::ERROR, log_message.AsStr()); // PRQA S 3224 #This is to check if error is something other than
                                                                          // ESRCH, print the string equivalent
                icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                return StdReturnType::FATAL_ERROR;
            }
        }
        else if (signo == SIGTERM)
        {
            /* For non-reporting process/reporting process, do an internal state reporting for TERMINATING. */
            if (StdReturnType::OK != stateReporter.DirectReportState(appId, StateNotification::Type::TERMINATING))
            {
                log::Log(Severity::ERROR, "ProcessDriverBase::sendSignal() - TERMINATING state report failed");
                icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                return StdReturnType::GENERAL_ERROR;
            }
            else
            {
                log::Log(Severity::INFO, "ProcessDriverBase::sendSignal() - DirectReport terminating successful");
            }
        }
        else
        {
            // do nothing
        }
    }
    else if (StdReturnType::INVALID_STATE == rv)
    {
        // The pid for this appId was already invalidated. This may happen when Process exited
        // and the prd termination routine already reset the pid, but the APL didn't have time
        // to notice it. This may lead to a process operation on invalidated appId<->pid. In
        // this case, this is not an error because we wanted to terminate the Process, which
        // is already temrinated.
        // See also Defect 405116
        return StdReturnType::OK;
    }
    else
    {
        exm::log::MessageString log_message;
        static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                "sendSignal() - not able to retrieve pid for appId=%ld", static_cast<int32_t>(appId)));

        exm::log::Log(exm::Severity::ERROR, log_message.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ProcessDriverBase::directSendSignal(const pid_t pid, Integer signo)
{
    if (0 != kill(pid, signo))
    {
        log::Log(Severity::INFO, "directSendSignal() Failed to send signal");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    return StdReturnType::OK;
}

StdReturnType ProcessDriverBase::initResourceGroups()
{
    // Init resource groups
    if (initResourceGroupOsService() != StdReturnType::OK)
    {
        exm::log::Log(
                exm::Severity::WARN,
                "ProcessDriverBase::initResourceGroups() - not able to init ResourceGroup management / Feature is now deactivated");
    }

    TRY(initAllResourceGroups());

    return StdReturnType::OK;
}

// RULECHECKER_comment(1, 1, check_member_function_missing_static, "This function is defined in the AUTOSAR specification.", false);
StdReturnType ProcessDriverBase::initAllResourceGroups()
{
    // Using ResourceGroups in case the OS specific part is not implemented leads to an error
    return StdReturnType::GENERAL_ERROR;
}

// RULECHECKER_comment(1, 1, check_member_function_missing_static, "This function is defined in the AUTOSAR specification.", false);
StdReturnType ProcessDriverBase::initResourceGroupOsService()
{
    // Using ResourceGroups in case the OS specific part is not implemented leads to an error
    return StdReturnType::GENERAL_ERROR;
}
} // namespace prd
} // namespace exm

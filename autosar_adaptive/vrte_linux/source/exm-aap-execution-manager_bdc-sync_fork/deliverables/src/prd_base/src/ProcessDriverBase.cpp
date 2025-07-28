//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ProcessDriverBase.cpp
/// @brief       Base class that tracks the termination and internal state of process. Contains
/// class implementation ProcessDriverBase.
/// @copyright   Robert Bosch GmbH 2018
/// @author      Jayanta

#include <unistd.h>
#include <spawn.h>
#include <sys/wait.h>

#include "utils/c/errno.hpp"         //wrapper to prevent direct inclusion of libc headers
#include "utils/c/stdlib.hpp"        //wrapper to prevent direct inclusion of libc headers
#include "utils/c/time.hpp"          //wrapper to prevent direct inclusion of libc headers
#include "utils/c/string.hpp"        //wrapper to prevent direct inclusion of libc headers
#include "utils/c/stdio.hpp"         //wrapper to prevent direct inclusion of libc headers
#include "utils/c/limits.hpp"        //wrapper to prevent direct inclusion of libc headers
#include "utils/c/signal.hpp"        //wrapper to prevent direct inclusion of libc headers

#include "prd_base/IExecInfo.hpp"
#include "prd_base/ProcessDriverBase.hpp"
#include "prd_base/ProcessDriverConfig.hpp"
#include "utils/Time.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace prd
{
ProcessDriverBase::ProcessDriverBase(
    rep::ICriticalError& repRef,
    fds::IProcessFd& procFd,
    fds::IFileDescriptor& fdGetter,
    IExecInstanceStaticDataAccessor& stat,
    IResourceGroupStaticDataAccessor& resGrpstat)
    : IExecutor()
    , IThread()
    , thterm()
    , execinfo()
    , stateReporter(
          repRef,
          fdGetter)
    , iprocfd(procFd)
    , istatDataAccessor(stat)
    , iresGrpstatDataAccessor(resGrpstat)
    , cancelTerminationTracking(false)
    , iexecinfo(&execinfo)
    , chdir_guard()
    , secpol(nullptr)
    , exm_sched_param()
    , exm_credentials() //PRQA S 2966 # All elements are initialized
    , icriterror(repRef)
    , iprocess(nullptr)
    , retThread(StdReturnType::OK)
{
    // left empty
}

ProcessDriverBase::~ProcessDriverBase()
{
    // left empty
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType ProcessDriverBase::get_parameters(
    spawn_param& spawn_parameters, const spawn_param_attr& spawn_parameter_attributes, utils::ProcessStaticAttributes& staticAttr)
{
    if(StdReturnType::OK != fill_spawn_param(spawn_parameters, spawn_parameter_attributes, staticAttr))
    {
        log::Log(Severity::ERROR, "fill_spawn_param failed");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ProcessDriverBase::fill_spawn_param(spawn_param& spawn_parameters, const spawn_param_attr& spawn_attr, utils::ProcessStaticAttributes& attr)
{   
    if (StdReturnType::OK != istatDataAccessor.GetProcessStaticAttributes(spawn_parameters.appId, spawn_attr.appCwdsize, spawn_attr.max_arguments, spawn_attr.max_envvars, attr))
    {
        log::Log(Severity::ERROR, "GetProcessStaticAttributes failed");
        return StdReturnType::GENERAL_ERROR;
    }

    // improve return value handling.
    static_cast<void>(spawn_parameters.execPath.TrySetNonEmptyStr(attr.execPath.AsStr()));

    // improve return value handling.
    static_cast<void>(spawn_parameters.execCwd.TrySetNonEmptyStr(attr.execCwd.AsStr()));

    if(attr.argvCount > 0)
    {
       spawn_parameters.execArgv = attr.execArgv; 
    }
    
    if(attr.envCount > 0)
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
    sched_param sched_prio;
    Integer const schedulingPolicy = sched_getscheduler(0);
    if( -1 ==  schedulingPolicy)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (0 != sched_getparam(0, &sched_prio))
    {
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
StdReturnType ProcessDriverBase::start(exm::apl::IProcess* proc, utils::ISecurityPolicy* secpol_)
{
    if (sysconf(_SC_NGROUPS_MAX) < static_cast<Longint>(EXM_MAX_SUPPLEMENTARY_GROUPS))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    gid_t glist[EXM_MAX_SUPPLEMENTARY_GROUPS];  // PRQA S 2410 # Array needed, as ExM is not
                                                                                                      // allowed to use the C++ STL library

    Integer const ngroups = getgroups(static_cast<Integer>(EXM_MAX_SUPPLEMENTARY_GROUPS), glist);  //PRQA S 3840,4127 #EXM_MAX_SUPPLEMENTARY_GROUPS (list size) is passed as a parameter to guarantee proper array operation
    if (ngroups < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(exm_credentials.setCredentials(getuid(), getgid(), ngroups, glist), "Setting credentials - uid,gid failed");  //PRQA S 3840 #ngroups (list size) is passed as a parameter to guarantee proper array operation
    if (nullptr == proc)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    TRY_MSG(getSchedulingParams(), "Not possible to get EM scheduling parameters");

    iprocess = proc;
    secpol = secpol_;

    TRY_MSG(initResourceGroups(),"ProcessDriverBase::start() - not able to init ResourceGroups");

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

    cancelTerminationTracking = false;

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
        cancelTerminationTracking = true;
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

    siginfo_t info;
    AppInstId appid = AppInstId::INVALID;
    const utils::Time t(INTCHILDPOLLING);

    while (!cancelTerminationTracking)
    {
        if (waitid(P_ALL, 0, &info, WEXITED) == -1)
        {
            /* check if any ExM started instance is currently running.
             * If none, retry tracking after some time */
            if (ECHILD == errno)  //PRQA S 3224 # errno is set in case of an error, see also POSIX specification of waitid().
            {
                if (StdReturnType::OK != t.RelativeSleep())
                {
                    log::Log(Severity::ERROR, "threadTrackTermination() - error while sleeping");
                    icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                    retThread = StdReturnType::FATAL_ERROR;
                    return;
                }
            }
            else
            {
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
                log::Log(Severity::ERROR, "threadTrackTermination() - (SIGCHLD != info.si_signo)");
                icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                continue;
            }
            else
            {
                if ((CLD_STOPPED == info.si_code) || (CLD_CONTINUED == info.si_code))
                {
                    log::Log(Severity::ERROR,
                        "threadTrackTermination() - (CLD_STOPPED == info.si_code || CLD_CONTINUED "
                        "== info.si_code)");
                    icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                    continue;
                }
                else
                {
                    /* process has terminated */
                    //[SWS_EM_01006]
                    handleTermination(info, appid);
                    static_cast<void>(info);
                    static_cast<void>(appid);
                    (void) appid;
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

#if (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)
    /* For non-reporting process/reporting process, do an internal state reporting for TERMINATING. */
    if (StdReturnType::OK
        != stateReporter.DirectReportState(appid, StateNotification::Type::TERMINATING))
    {
        log::Log(Severity::ERROR, "threadTrackTermination() - TERMINATING state report failed");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return;
    }
#else
    /* take care of TERMINATING state reporting */
    if (appInfo.isReporting)
    {
        /* For a reporting process, check for the state reporting and do state transition
         * accordingly. */
        if (stateReporter.ReportStateChangesIfPossible(appid) != StdReturnType::OK)
        {
            log::Log(Severity::ERROR,
                "threadTrackTermination() - error while calling ReportStateChangeIfPossible(%d)",
                static_cast<Integer>(appid));
            icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        }
    }
    else
    {
        /* For non-reporting process, do an internal state reporting for TERMINATING. */
        if (StdReturnType::OK
            != stateReporter.DirectReportState(appid, StateNotification::Type::TERMINATING))
        {
            log::Log(Severity::ERROR, "threadTrackTermination() - TERMINATING state report failed");
            icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
            return;
        }
    }
#endif

    apl::IProcess::AppTermState term_state = apl::IProcess::AppTermState::TERM_FAILURE; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else                                                                                                                  // level 8 warning( PRQA 4101) will be introduced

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
        log::Log(Severity::WARN, "ProcessDriverBase::handleTermination - Unexpected termination for process with appId = %d", static_cast<Integer>(appid));
        term_state = apl::IProcess::AppTermState::TERM_FAILURE;
    }

    if (StdReturnType::OK != iexecinfo->resetPid(appid))
    {
        log::Log(Severity::ERROR, "threadTrackTermination() - resetPid() failed");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
    }
    else if (
        StdReturnType::OK
        != stateReporter.DirectReportState(
               appid, StateNotification::Type::TERMINATED, term_state, info))
    {
        log::Log(Severity::ERROR, "threadTrackTermination() - DirectReportState() failed");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
    }
    else
    {
        // Nothing to do
    }
}

StdReturnType
ProcessDriverBase::sendSignal(const AppInstId appId, Integer signo, const bool isReporting)
{
    (void)isReporting;

    if (appId == AppInstId::INVALID)
    {
        log::Log(Severity::ERROR,
            "sendSignal() - Invalid parameters for appId=%d", static_cast<int32_t>(appId));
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
            if (errno != ESRCH)  //PRQA S 3224 #errno ESRCH is checked for validating the case when terminate call is made to an app which is already terminated.
            {
                exm::log::Log(exm::Severity::ERROR,
                    "sendSignal() - not able to retrieve pid for appId=%d, errno=%s",
                    static_cast<int32_t>(appId),
                    strerror(errno));  //PRQA S 3224 #This is to check if error is something other than ESRCH, print the string equivalent
                icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                return StdReturnType::FATAL_ERROR;
            }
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
        exm::log::Log(exm::Severity::ERROR,
            "sendSignal() - not able to retrieve pid for appId=%d", static_cast<int32_t>(appId));
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ProcessDriverBase::initResourceGroups()
{
    //Init resource groups
    if(initResourceGroupOsService() != StdReturnType::OK)
    {
        exm::log::Log(exm::Severity::WARN, "ProcessDriverBase::initResourceGroups() - not able to init ResourceGroup management / Feature is now deactivated");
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
}
} // namespaces

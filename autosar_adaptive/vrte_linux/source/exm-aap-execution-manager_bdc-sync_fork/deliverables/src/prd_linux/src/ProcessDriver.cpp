//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ProcessDriver.cpp
/// @brief       Spawns and terminates a process under Linux. Contains class implementation
/// ProcessDriver.
/// @copyright   Robert Bosch GmbH 2018
/// @author      Jayanta

#include "utils/c/stdlib.hpp"      //wrapper to prevent direct inclusion of libc headers

#include "prd/ProcessDriver.hpp"
#include "utils/Time.hpp"
#include "log/Debug.hpp"
#include "utils/Types.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/SchedulingParameters.hpp"

#include "utils/c/errno.hpp"
#include <sys/resource.h>


namespace exm
{
namespace prd
{
ProcessDriver::ProcessDriver(
    rep::ICriticalError& rep,
    fds::IProcessFd& procFd,
    fds::IFileDescriptor& fdGetter,
    IExecInstanceStaticDataAccessor& stat,
    IResourceGroupStaticDataAccessor& resGrpstat) // added missing attribute on PrdLinux
    : ProcessDriverBase::ProcessDriverBase(rep, procFd, fdGetter, stat, resGrpstat)
{

    // left empty
}

ProcessDriver::~ProcessDriver()
{
    // left empty
}

void ProcessDriver::init_child_and_exec(spawn_param& spawn_parameters, fds::CloseFileAction close_fa)
{
    // Get the scheduling parameter and policy
    utils::SchedulingParameters schedulingParam;

    spawn_parameters.instattr.get_SchedulingParameters(schedulingParam);
    if (true != schedulingParam.IsSchedulingConfigured())
    {
       schedulingParam = exm_sched_param;
    }

    if (0 != sched_setscheduler(0, schedulingParam.Get_SchedulingPolicy(), schedulingParam.Get_SchedulingPriority()))
    {
        // ERROR! Could not set scheduler
        log::Log(Severity::ERROR, "spawn() - Could not set scheduling policy or parameters for the child process");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }
    // improve return value handling.
    static_cast<void>(configureLimits(spawn_parameters.instattr.GetProcessLimits()));

    // Close all the opened file descriptors
    if (StdReturnType::OK != closeFileDesc(close_fa))
    {
        log::Log(Severity::ERROR, "spawn() - Failed to close opened file descriptor()");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }
    // Set GID
    if (0 != setgid(spawn_parameters.instattr.get_gid()))
    {
        // ERROR! Could not set gid
        log::Log(Severity::ERROR, "spawn() - Could not set gid for the child process");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }
    // Set UID
    if (0 != setuid(spawn_parameters.instattr.get_uid()))
    {
        // ERROR! Could not set uid
        log::Log(Severity::ERROR, "spawn() - Could not set uid for the child process");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }


    // Set the child's PGID to be equal to its PID
    if (0 != setpgid(0, getpid()))
    {
        // ERROR! Could not set pgid
        log::Log(Severity::ERROR, "spawn() - failed to set PGID of child process");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }


    // Set the child's PGID to be equal to its PID
    if (0 != setpgid(0, getpid()))
    {
        // ERROR! Could not set pgid
        log::Log(Severity::ERROR, "spawn() - failed to set PGID of child process");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }
    // Set CPU affinity
    {
        // cpu_set_t: Its a bitset where each bit represents a CPU.
        cpu_set_t cpuset;
        // CPU_ZERO: This macro initializes the CPU set to the empty set.
        /* RULECHECKER_comment(2, 1, check_plain_char_usage, "Since external libraries implicitly cast type char to type int.", true) */
        /* RULECHECKER_comment(1, 1, check_function_return_unused, "Cannot get the return value from external library", true) */
        CPU_ZERO(&cpuset);

        if (0 != sched_getaffinity(0, sizeof(cpu_set_t), &cpuset))
        {
            // ERROR! Could not get affinity
            log::Log(Severity::ERROR, "spawn() -  sched_getaffinity ERROR");
            icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
            _exit(EXIT_FAILURE);
        }
        
        uint32_t newCPUMaskU32 = spawn_parameters.instattr.get_cpumask();
        uint32_t maxbit = (sizeof(uint32_t)*8);
        for(uint32_t bit =0U; bit<maxbit;bit++)
        {
            if (newCPUMaskU32 & (1UL << bit))
            {
                /* RULECHECKER_comment(1, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
                CPU_SET(bit,&cpuset);
            }
        }

        if (0 != sched_setaffinity(0, sizeof(cpuset), &cpuset))
        {
            // ERROR! Could not set affinity
            log::Log(Severity::ERROR, "spawn() - failed to set CPUMASK");
            icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
            _exit(EXIT_FAILURE);
        }
    }
    // Set current working directory for child
    if (0 != chdir(spawn_parameters.execCwd.AsStr()))
    {
        log::Log(Severity::ERROR, "spawn() - chdir() failed");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }

    /* Create executable filename */
    // improve return value handling.
    static_cast<void>(execve(spawn_parameters.execPath.AsStr(), spawn_parameters.execArgv, spawn_parameters.execEnvVars));

    // If execve returns, it must have failed
    log::Log(Severity::ERROR, "spawn() - exec() failed: %s", strerror(errno));
    icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
    _exit(EXIT_FAILURE);
}

StdReturnType ProcessDriver::spawn(const AppInstId app_id, const bool isReporting)
{
    // validate the AppInstId parameter
    if (app_id == AppInstId::INVALID)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    spawn_param_attr spawn_parameter_attributes;
    spawn_parameter_attributes.appCwdsize = DIR_SIZE;
    spawn_parameter_attributes.max_arguments = MAX_ARGS;
    spawn_parameter_attributes.max_envvars = MAX_ENVS;

    char* argv[MAX_ARGS + 2U]; // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++
                               // STL library
    char* envp[MAX_ENVS + MAX_FD_PIPE + 1U]; // PRQA S 2410 # Array needed, as ExM is not allowed to
                                             // use the C++ STL library

    spawn_param spawn_parameters;
    spawn_parameters.appId = app_id;
    spawn_parameters.execArgv = argv;
    spawn_parameters.execEnvVars = envp;
    spawn_parameters.envCount = 0U;

    utils::ProcessStaticAttributes staticAttr;
    staticAttr.appId = spawn_parameters.appId;
    staticAttr.envCount = 0U;
    staticAttr.argvCount = 0U; 

    staticAttr.execArgv = nullptr;
    staticAttr.execEnvVars = nullptr;

    if (StdReturnType::OK != get_parameters(spawn_parameters, spawn_parameter_attributes, staticAttr))
    {
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return StdReturnType::GENERAL_ERROR;
    }

    // Get the scheduling parameter and policy
    utils::SchedulingParameters schedulingParam;
    spawn_parameters.instattr.get_SchedulingParameters(schedulingParam);
    if (true != schedulingParam.IsSchedulingConfigured())
    {
        schedulingParam = exm_sched_param;
    }

    // Check the scheduling parameter and policy
    if (!schedulingParam.isValidSchedulingParameters(
            schedulingParam.Get_SchedulingPolicy(), 
            schedulingParam.Get_SchedulingPriority()->sched_priority))
    {
        log::Log(Severity::ERROR, "spawn() - Invalid scheduling parameters for the child process");
        icriterror.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::INVALID_ARGUMENTS;
    }

    // Check the existence of file
    if (access(spawn_parameters.execPath.AsStr(), F_OK) == -1)
    {
        log::Log(Severity::ERROR, "spawn() - Executable Not found");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    if (isReporting)
    {
        if (stateReporter.PrepareProcess(spawn_parameters.appId) != StdReturnType::OK)
        {
            return StdReturnType::FATAL_ERROR;
        }
    }

    // lock FDS. will be unlocked after fork/exec.
    if (StdReturnType::OK != iprocfd.LockServer())
    {
        icriterror.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return StdReturnType::FATAL_ERROR;
    }

    { // dont put any return statement before unlock

        StdReturnType ret = StdReturnType::OK;
        // get the file descriptors and validate
        fds::CloseFileAction close_fa;

        // (MAX_FD_PIPE + 1) for NULL termination
        if (StdReturnType::OK
            != iprocfd.GetProcessFd(
                   spawn_parameters.appId,
                   &spawn_parameters.execEnvVars[spawn_parameters.envCount],
                   MAX_FD_PIPE + 1,
                   close_fa))
        {
            log::Log(Severity::ERROR, "spawn() - GetProcessFd() failed");
            icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
            ret = StdReturnType::GENERAL_ERROR;
        }
        else
        {
            utils::Mutex& mutex = iexecinfo->getMutex();
            // We intentionally don't use the LOCK macro as other non-RAII
            // resources here need to be cleaned up afterwards, so we can't
            // return early.
            utils::MutexGuard execInfoGuard(mutex);
            if (execInfoGuard.GetMutexReturnType() != StdReturnType::OK)
            {
                log::Log(Severity::ERROR,
                    "spawn() - Failed to acquire the mutex for mapping the PID to the App ID");
                icriterror.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
                ret = StdReturnType::FATAL_ERROR;
            }
            else
            {
                // Call fork
                pid_t childpid = fork();
                if (childpid < 0)
                {
                    // fork failed
                    log::Log(Severity::ERROR, "spawn() - fork() failed with errno='%s'", strerror(errno));
                    icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                    ret = StdReturnType::FATAL_ERROR;
                }
                else if (childpid == 0)
                {
                    // Lock to protect chdir
                    // Note: init_child_and_exec is called with mutex lock to protect chdir()
                    if (StdReturnType::OK != chdir_guard.Lock())
                    {
                        log::Log(Severity::ERROR, "HandleFileAndSpawn:: chdir_guard lock failed!");
                        icriterror.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
                        ret = StdReturnType::FATAL_ERROR;
                    }
                    init_child_and_exec(spawn_parameters, close_fa);
                }
                else
                {
                    // Process Driver spawn success
                    DEBUG_INFO_F(
                        "spawn() successful for appId = %d, pid = %d, path = %s",
                        static_cast<Integer>(spawn_parameters.appId),
                        childpid,
                        spawn_parameters.execPath.AsStr());
                    // improve return value handling.
                    static_cast<void>(iexecinfo->setPidUnsafe(spawn_parameters.appId, childpid));
                    if (!isReporting)
                    {
                        if (StdReturnType::OK
                            != stateReporter.DirectReportState(
                                   spawn_parameters.appId, StateNotification::Type::RUNNING))
                        {
                            icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
                            ret = StdReturnType::GENERAL_ERROR;
                        }
                    }
                }
            }
        }

        // FIXME: This unlock does not actually do anything, see:
        // https://rb-ubk-clm-02.de.bosch.com:9443/ccm/web/projects/VRTE%20SAFe%20%28ccm%29#action=com.ibm.team.workitem.viewWorkItem&id=410776

        // unlock chdir_guard
        if (StdReturnType::OK != chdir_guard.Unlock())
        {
            log::Log(Severity::ERROR, "spawn() - chdir_guard unlock failed!");
            icriterror.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
            ret = StdReturnType::FATAL_ERROR;
        }
        // unlock FDS
        if (StdReturnType::OK != iprocfd.ReleaseServer())
        {
            log::Log(Severity::ERROR, "spawn() - iprocfd.ReleaseServer failed!");
            icriterror.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
            return StdReturnType::FATAL_ERROR;
        }

        return ret;
    }
}

StdReturnType ProcessDriver::terminate(const AppInstId appId, const bool isReporting)
{
    return sendSignal(appId, SIGTERM, isReporting);
}

StdReturnType ProcessDriver::terminateForced(const AppInstId appId, const bool isReporting)
{
    return sendSignal(appId, SIGKILL, isReporting);
}

StdReturnType ProcessDriver::closeFileDesc(const fds::CloseFileAction close_fa)
{
    StdReturnType ret = StdReturnType::OK;

    for (uint32_t i = 0; i < close_fa.n_of_fds; i++)
    {
        if (close(close_fa.fds[i]) != 0)
        {
            ret = StdReturnType::FATAL_ERROR;
            break;
        }
    }
    return ret;
}

StdReturnType ProcessDriver::initAllResourceGroups()
{
    return StdReturnType::OK;
}

StdReturnType ProcessDriver::initResourceGroupOsService()
{
    return StdReturnType::OK;
}


StdReturnType ProcessDriver::configureLimits(const utils::ProcessLimits& plimits)
{
    utils::ProcessLimit::LimitValue ramValue = 0;

    // improve return value handling.
    static_cast<void>(plimits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, ramValue));

    if(ramValue > 0)
    {
        rlimit limits;
        limits.rlim_max = ramValue;

        limits.rlim_cur = limits.rlim_max;

        if(setrlimit(RLIMIT_STACK, &limits) != 0)
        {
            log::Log(Severity::ERROR, "SetRLimit() - Failed to set rlimit for RAM errno: %s", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }

    }

    utils::ProcessLimit::LimitValue heapValue = 0;

    // improve return value handling.
    static_cast<void>(plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, heapValue));

    if(heapValue > 0)
    {
        rlimit limits;
        limits.rlim_max = heapValue;

        limits.rlim_cur = limits.rlim_max;

        if(setrlimit(RLIMIT_DATA, &limits) != 0)
        {
            log::Log(Severity::ERROR, "SetRLimit() - Failed to set rlimit for HEAP errno: %s", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }

    }

    utils::ProcessLimit::LimitValue memValue = 0;

    // improve return value handling.
    static_cast<void>(plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, memValue));

    if(memValue > 0)
    {
        rlimit limits;
        limits.rlim_max = memValue;

        limits.rlim_cur = limits.rlim_max;

        if(setrlimit(RLIMIT_AS, &limits) != 0)
        {
            log::Log(Severity::ERROR, "SetRLimit() - Failed to set rlimit for ADRESSSPACE errno: %s", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }

    }

    utils::ProcessLimit::LimitValue cpuValue = 0;

    // improve return value handling.
    static_cast<void>(plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, cpuValue));

    if(cpuValue > 0)
    {
        rlimit limits;
        limits.rlim_max = cpuValue;

        limits.rlim_cur = limits.rlim_max; 

        if(setrlimit(RLIMIT_CPU, &limits) != 0) //SWS_EM_02103
        {
            log::Log(Severity::ERROR, "SetRLimit() - Failed to set rlimit for CPU errno: %s", strerror(errno));
            return StdReturnType::GENERAL_ERROR;
        }

    }

    return StdReturnType::OK;
}

}
} // namespaces

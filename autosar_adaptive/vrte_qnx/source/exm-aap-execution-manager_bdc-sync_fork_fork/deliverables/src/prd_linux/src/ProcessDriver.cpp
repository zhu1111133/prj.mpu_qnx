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

/// @file        ProcessDriver.cpp
/// @brief       Spawns and terminates a process under Linux. Contains class implementation
/// ProcessDriver.
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Jayanta

#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers

#include "log/Debug.hpp"
#include "prd/ProcessDriver.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/SchedulingParameters.hpp"
#include "utils/Time.hpp"
#include "utils/Types.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "UnrecoverableStateAccessor.hpp"
#include "log/ILog.hpp"

#include "ara/core/string.h"
#include "utils/c/errno.hpp"
#include <sys/resource.h>
#include <grp.h>

namespace exm
{
namespace prd
{
/* RULECHECKER_comment(4, 1, check_max_instructions, "Not so difficult to read the codes now. We will reduce number of instructions
 * after refactoring.", true) */
/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
void ProcessDriver::init_child_and_exec(spawn_param& spawn_parameters)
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
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
        log::Log(Severity::ERROR, "spawn() - Could not set scheduling policy or parameters for the child process");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }
    // improve return value handling.
    static_cast<void>(configureLimits(spawn_parameters.instattr.GetProcessLimits()));

    // Set GID
    if (0 != setgid(spawn_parameters.instattr.get_gid()))
    {
        // ERROR! Could not set gid
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

        log::Log(Severity::ERROR, "spawn() - Could not set gid for the child process");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }

    utils::Credentials::Groups& group = spawn_parameters.instattr.get_glist();
    size_t no_of_groups = static_cast<size_t>(spawn_parameters.instattr.get_ngroups());

    if (no_of_groups != 0U)
    {
        // Set SGID
        if (0 != setgroups(no_of_groups, group.data()))
        {
            // ERROR! Could not set sgid
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

            log::Log(Severity::ERROR, "spawn() - Could not set sgid for the child process");
            icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
            _exit(EXIT_FAILURE);
        }
    }
    else
    {
        log::Log(Severity::INFO, "SGID is not set in ARXML");

        // Remove SGID
        if (0 != setgroups(0U, NULL))
        {
            // ERROR! Could not remove sgid
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

            log::Log(Severity::ERROR, "spawn() - Could not remove child process sgid");
            icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
            _exit(EXIT_FAILURE);
        }
    }

    // Set UID
    if (0 != setuid(spawn_parameters.instattr.get_uid()))
    {
        // ERROR! Could not set uid
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

        log::Log(Severity::ERROR, "spawn() - Could not set uid for the child process");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }

    // Set the child's PGID to be equal to its PID
    if (0 != setpgid(0, getpid()))
    {
        // ERROR! Could not set pgid
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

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

        uint32_t newCPUMaskU32 = spawn_parameters.instattr.get_cpumask();
        uint32_t maxbit = static_cast<uint32_t>(sizeof(uint32_t) * 8UL);
        for (uint32_t bit = 0U; bit < maxbit; bit++)
        {
            if (newCPUMaskU32 & static_cast<uint32_t>(1UL << bit))
            {
                // clang-format off
                /* RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "This is the definition provided by the OS and therefore deviates.", true) */
                /* RULECHECKER_comment(1, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
                CPU_SET(bit, &cpuset);
                // clang-format on
            }
        }

        if (0 != sched_setaffinity(0, sizeof(cpuset), &cpuset))
        {
            // ERROR! Could not set affinity
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

            log::Log(Severity::ERROR, "spawn() - failed to set CPUMASK");
            icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
            _exit(EXIT_FAILURE);
        }
    }
    // Set current working directory for child
    if (0 != chdir(spawn_parameters.execCwd.AsStr()))
    {
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

        log::Log(Severity::ERROR, "spawn() - chdir() failed");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        _exit(EXIT_FAILURE);
    }

    /* Create executable filename */
    // improve return value handling.
    /* RULECHECKER_comment(3, 2, check_pointer_qualifier_cast_const, "Remove const for standard library with char type arguments.", true);
     */
    static_cast<void>(
            execve(spawn_parameters.execPath.AsStr(),
                   const_cast<char**>(spawn_parameters.execArgv),
                   const_cast<char**>(spawn_parameters.execEnvVars)));

    // If execve returns, it must have failed
    exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
    unrecoverableStateAccessor.Open();
    unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("spawn() - exec() failed: %s", strerror(errno)));

    log::Log(Severity::ERROR, log_message.AsStr());
    icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
    _exit(EXIT_FAILURE);
}

/* RULECHECKER_comment(6, 1, check_max_control_nesting_depth, "Not so difficult to read the codes now. We will reduce nesting depth after
 * refactoring.", true) */
/* RULECHECKER_comment(4, 1, check_max_instructions, "Not so difficult to read the codes now. We will reduce number of instructions
 * after refactoring.", true) */
/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
StdReturnType ProcessDriver::spawn(const AppInstId app_id, const bool isReporting)
{
    // validate the AppInstId parameter
    if (app_id == AppInstId::INVALID)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    const char* argv[MAX_ARGS + 2U]{};               // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++
                                                     // STL library
    const char* envp[MAX_ENVS + MAX_FD_PIPE + 1U]{}; // PRQA S 2410 # Array needed, as ExM is not allowed to
                                                     // use the C++ STL library

    spawn_param spawn_parameters;
    spawn_parameters.appId = app_id;
    spawn_parameters.execArgv = argv;
    spawn_parameters.execEnvVars = envp;
    spawn_parameters.envCount = 0U;

    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    utils::ProcessStaticAttributes staticAttr;
    staticAttr.appId = spawn_parameters.appId;
    staticAttr.envCount = 0U;
    staticAttr.argvCount = 0U;

    staticAttr.execArgv = nullptr;
    staticAttr.execEnvVars = nullptr;

    // coverity[STACK_USE] I have  confirmed that the stack size does not exceed 256 KB, so there's no problem.
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    ListEnvVariablesAndArguments listEnvAndArg;

    if (StdReturnType::OK != get_parameters(spawn_parameters, staticAttr, listEnvAndArg))
    {
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return StdReturnType::GENERAL_ERROR;
    }
    if (!spawn_parameters.instattr.IsSecureIdConfigured())
    {
        log::Log(Severity::ERROR, "spawn() - Not configured the uid , gid for the child process");
        icriterror.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::INVALID_ARGUMENTS;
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
                schedulingParam.Get_SchedulingPolicy(), schedulingParam.Get_SchedulingPriority()->sched_priority))
    {
        log::Log(Severity::ERROR, "spawn() - Invalid scheduling parameters for the child process");
        icriterror.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::INVALID_ARGUMENTS;
    }

    // Check the existence of file
    if (access(spawn_parameters.execPath.AsStr(), F_OK) == -1)
    {
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
        unrecoverableStateAccessor.Open();
        unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

        log::Log(Severity::ERROR, "spawn() - Executable Not found");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    if (isReporting)
    {
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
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

        auto& ref = exm::utils::PtrToArrayRef(spawn_parameters.execEnvVars);

        // (MAX_FD_PIPE + 1) for NULL termination
        if (StdReturnType::OK != iprocfd.GetProcessEnv(spawn_parameters.appId, &ref[spawn_parameters.envCount], MAX_FD_PIPE + 1U))
        {
            log::Log(Severity::ERROR, "spawn() - GetProcessEnv() failed");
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
                log::Log(Severity::ERROR, "spawn() - Failed to acquire the mutex for mapping the PID to the App ID");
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
                    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
                    exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
                    unrecoverableStateAccessor.Open();
                    unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
                    exm::log::MessageString log_message;
                    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("spawn() - fork() failed with errno='%s'", strerror(errno)));

                    log::Log(Severity::ERROR, log_message.AsStr());
                    icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                    ret = StdReturnType::FATAL_ERROR;
                }
                else if (childpid == 0)
                {
                    // The logger class has a mutex resource, and the EXM spawns the process at fork () and copies the mutex resource, which
                    // can cause deadlock. To resolve this, stop ExM logging.
                    log::LogStop();

                    // Lock to protect chdir
                    // Note: init_child_and_exec is called with mutex lock to protect chdir()
                    if (StdReturnType::OK != chdir_guard.Lock())
                    {
                        log::Log(Severity::ERROR, "HandleFileAndSpawn:: chdir_guard lock failed!");
                        icriterror.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
                        ret = StdReturnType::FATAL_ERROR;
                    }
                    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
                    init_child_and_exec(spawn_parameters);
                }
                else
                {
                    // Process Driver spawn success
                    exm::log::MessageString log_message;
                    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                            "spawn() successful for appId = %d, pid = %d, path = %s",
                            static_cast<Integer>(spawn_parameters.appId),
                            childpid,
                            spawn_parameters.execPath.AsStr()));

                    log::Log(Severity::DEBUG, log_message.AsStr());
                    // improve return value handling.
                    static_cast<void>(iexecinfo->setPidUnsafe(spawn_parameters.appId, childpid));
                    if (!isReporting)
                    {
                        if (StdReturnType::OK != stateReporter.DirectReportState(spawn_parameters.appId, StateNotification::Type::RUNNING))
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
    log::Log(Severity::CT_DEBUG, "ProcessDriver::terminate() sends SIGTERM");
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    return sendSignal(appId, SIGTERM, isReporting);
}

StdReturnType ProcessDriver::terminateForced(const AppInstId appId, const bool isReporting)
{
    log::Log(Severity::CT_DEBUG, "ProcessDriver::terminateForced() sends SIGKILL");
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    return sendSignal(appId, SIGKILL, isReporting);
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
    utils::ProcessLimit::LimitValue ramValue = 0U;

    // improve return value handling.
    static_cast<void>(plimits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, ramValue));

    if (ramValue > 0U)
    {
        rlimit limits;
        limits.rlim_max = ramValue;

        limits.rlim_cur = limits.rlim_max;

        if (setrlimit(RLIMIT_STACK, &limits) != 0)
        {
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

            exm::log::MessageString log_message;
            static_cast<void>(
                    log_message.TryPrintIntoAsFarAsPossible("SetRLimit() - Failed to set rlimit for RAM errno: %s", strerror(errno)));

            log::Log(Severity::ERROR, log_message.AsStr());
            return StdReturnType::GENERAL_ERROR;
        }
    }

    utils::ProcessLimit::LimitValue heapValue = 0U;

    // improve return value handling.
    static_cast<void>(plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, heapValue));

    if (heapValue > 0U)
    {
        rlimit limits;
        limits.rlim_max = heapValue;

        limits.rlim_cur = limits.rlim_max;

        if (setrlimit(RLIMIT_DATA, &limits) != 0)
        {
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

            exm::log::MessageString log_message;
            static_cast<void>(
                    log_message.TryPrintIntoAsFarAsPossible("SetRLimit() - Failed to set rlimit for HEAP errno: %s", strerror(errno)));

            log::Log(Severity::ERROR, log_message.AsStr());
            return StdReturnType::GENERAL_ERROR;
        }
    }

    utils::ProcessLimit::LimitValue memValue = 0U;

    // improve return value handling.
    static_cast<void>(plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, memValue));

    if (memValue > 0U)
    {
        rlimit limits;
        limits.rlim_max = memValue;

        limits.rlim_cur = limits.rlim_max;

        if (setrlimit(RLIMIT_AS, &limits) != 0)
        {
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);

            exm::log::MessageString log_message;
            static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
                    "SetRLimit() - Failed to set rlimit for ADRESSSPACE errno: %s", strerror(errno)));

            log::Log(Severity::ERROR, log_message.AsStr());
            return StdReturnType::GENERAL_ERROR;
        }
    }

    utils::ProcessLimit::LimitValue cpuValue = 0U;

    // improve return value handling.
    static_cast<void>(plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, cpuValue));

    if (cpuValue > 0U)
    {
        rlimit limits;
        limits.rlim_max = cpuValue;

        limits.rlim_cur = limits.rlim_max;

        if (setrlimit(RLIMIT_CPU, &limits) != 0) // SWS_EM_02103
        {
            exm::psn::UnrecoverableStateAccessor unrecoverableStateAccessor;
            unrecoverableStateAccessor.Open();
            unrecoverableStateAccessor.SetUnrecoverableState(psc::ProcessStateClientErrc::kNoOsInteraction);
            exm::log::MessageString log_message;
            static_cast<void>(
                    log_message.TryPrintIntoAsFarAsPossible("SetRLimit() - Failed to set rlimit for CPU errno: %s", strerror(errno)));

            log::Log(Severity::ERROR, log_message.AsStr());
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

} // namespace prd
} // namespace exm

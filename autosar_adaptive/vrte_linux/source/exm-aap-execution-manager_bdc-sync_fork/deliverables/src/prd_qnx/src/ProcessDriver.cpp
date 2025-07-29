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
/// @brief       Spawns and terminates a process under QNX. Contains class implementation ProcessDriver.
/// @copyright   Robert Bosch GmbH 2018
/// @author      Jayanta

#include <unistd.h>

#include "log/Debug.hpp"
#include "prd/ProcessDriver.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/ResourceGroupId.hpp"
#include "utils/SchedulingParameters.hpp"
#include "utils/String.hpp"
#include "utils/Time.hpp"
#include "utils/Types.hpp"
#include "utils/ProcessStaticAttributes.hpp"

namespace exm
{
namespace prd
{
ProcessDriver::ProcessDriver(
    rep::ICriticalError& rep,
    fds::IProcessFd& procFd,
    fds::IFileDescriptor& fdGetter,
    IExecInstanceStaticDataAccessor& stat,
    IResourceGroupStaticDataAccessor& resGrpstat)
    : ProcessDriverBase::ProcessDriverBase(rep, procFd, fdGetter, stat, resGrpstat), exm_dir(), resGrpDyn(), rgroup_mgmt()
{
    // Set current working directory for child
    if (nullptr == getcwd(exm_dir, DIR_SIZE)) //PRQA S 4127 # No explicit check required for arguments as performing check for return value
    {
        log::Log(Severity::ERROR, "ProcessDriver() - getting cwd of exm failed");
        exm_dir[0] = '\0';        // update null terminated buffer in error case
    }
}

ProcessDriver::~ProcessDriver()
{
    // left empty
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.
StdReturnType ProcessDriver::set_spawn_attributes_security(posix_spawnattr_t& spawn_attributes, utils::ExecInstanceAttr& inst_attributes)
{
    uint32_t flagsQNX = 0U;
    utils::String<utils::MAXSIZE_SECPOL_TYPE_NAME> const& sec_pol_name = inst_attributes.get_qnx_secpol_type_name();
    if (0 != posix_spawnattr_getxflags(&spawn_attributes, &flagsQNX))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    flagsQNX |= static_cast<uint32_t>(POSIX_SPAWN_EXPLICIT_CPU);
    flagsQNX |= static_cast<uint32_t>(POSIX_SPAWN_SETCRED);
    if (!sec_pol_name.IsEmpty())
    {
        flagsQNX |= static_cast<uint32_t>(POSIX_SPAWN_SETTYPEID);
    }
    if (0 != posix_spawnattr_setxflags(&spawn_attributes, flagsQNX))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    if (0 != posix_spawnattr_setrunmask(&spawn_attributes, inst_attributes.get_cpumask()))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    if (0
        != posix_spawnattr_setcred(
            &spawn_attributes, inst_attributes.get_uid(), inst_attributes.get_gid()))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    if (sec_pol_name.IsEmpty())
    {
        // no error, no secpol configured for this Process
        return StdReturnType::OK;
    }

    if (nullptr == secpol)
    {
        log::Log(Severity::ERROR, "set_spawn_attributes - secpol is null");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    uint32_t type_id = 0U;
    if (StdReturnType::OK != secpol->getQNXSecpol(iprocfd.getServerGuard(), sec_pol_name.AsStr(), type_id))
    {

        log::Log(Severity::ERROR, "set_spawn_attributes - getQNXSecpol() failed for sec_pol_name='%s'", sec_pol_name.AsStr());
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    if (0 != posix_spawnattr_settypeid(&spawn_attributes, type_id))
    {
        log::Log(Severity::ERROR, "set_spawn_attributes - posix_spawnattr_settypeid() failed");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    return StdReturnType::OK;
}
StdReturnType ProcessDriver::set_spawn_attributes(
    posix_spawnattr_t& spawn_attributes, utils::ExecInstanceAttr& inst_attributes)
{
    if (0 != posix_spawnattr_init(&spawn_attributes))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    // Get the scheduling parameter and policy
    utils::SchedulingParameters schedulingParam;
    inst_attributes.get_SchedulingParameters(schedulingParam);
    if (true != schedulingParam.IsSchedulingConfigured())
    {
        // No scheduling parameters configured for this Process, use the default parameters
        schedulingParam = exm_sched_param;
    }

    // Check the scheduling parameter and policy
    if (!schedulingParam.isValidSchedulingParameters(
            schedulingParam.Get_SchedulingPolicy(), 
            schedulingParam.Get_SchedulingPriority()->sched_priority))
    {
        icriterror.report(rep::ICriticalError::CriticalError::INVALID_ARGUMENT);
        return StdReturnType::INVALID_ARGUMENTS;
    }

    if (0 != posix_spawnattr_setschedparam(&spawn_attributes, schedulingParam.Get_SchedulingPriority()))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    if (0 != posix_spawnattr_setschedpolicy(&spawn_attributes, schedulingParam.Get_SchedulingPolicy()))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    // set the pgid same as child pid
    if (0 != posix_spawnattr_setpgroup(&spawn_attributes, 0))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    // set the spawn attribute flags
    uint32_t flags = 0U;
    if (0 != posix_spawnattr_getxflags(&spawn_attributes, &flags))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    flags
        |= (static_cast<uint32_t>(POSIX_SPAWN_SETSCHEDULER)
            | static_cast<uint32_t>(POSIX_SPAWN_SETPGROUP)
            | static_cast<uint32_t>(POSIX_SPAWN_HOLD));

    if (0 != posix_spawnattr_setxflags(&spawn_attributes, flags))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    if (StdReturnType::OK != set_spawn_attributes_security(spawn_attributes, inst_attributes))
    {
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ProcessDriver::AtomicallySpawnProcess(
    spawn_param& spawn_parameters,
    posix_spawnattr_t& attr,
    posix_spawn_file_actions_t& fa)
{
    if (nullptr == iexecinfo)
    {
        log::Log(Severity::ERROR, "AtomicallySpawnProcess() - iexecinfo is nullptr");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    utils::Mutex& mutex = iexecinfo->getMutex();
    LOCK_REPORT(
        mutex,
        icriterror,
        StdReturnType::FATAL_ERROR,
        "AtomicallySpawnProcess() - Failed to acquire the mutex for mapping the PID to the App ID");

    pid_t childpid = 0;

    if (0 == chdir(spawn_parameters.execCwd.AsStr()))
    {
        char exe_path[MAX_PATH_LENGTH + 3U]; // PRQA S 2410 # Array needed, as ExM is not
                                             // allowed to use the C++ STL library
        /* Create executable filename */
        const char* const formatting = "./%s";
        // Use argv as an array reference to enable indexing without MISRA warnings
        auto& argv = exm::utils::PtrToArrayRef(spawn_parameters.execArgv);

        (void)snprintf(exe_path, sizeof(exe_path), formatting, argv[0]); // PRQA S 4127 # No explicit check required on argumnts //  as operation performed with std lib fnct
        
        auto lambda = [&] () // PRQA S 4127 # No further check required for arguments used in TRY statement
        {
            // Problem 469178: CWD is not properly restored in error case
            return ScopedSetGroups(spawn_parameters, [&] // PRQA S 1144 # ExM is compiled with C++11 feature enabled.
                                    {
                                        if (StdReturnType::OK != log::LockLogger())
                                        {
                                            icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                                            return StdReturnType::FATAL_ERROR;
                                        }

                                        bool spawn_error = false;

                                        // If posix_spawn() fails because of a "bad file descriptor" (EBADF), we retry to
                                        // call it up to 3 times. This may happen if an operation is made on a file
                                        // descriptor that is not under the controll of the exm, e.g. from another
                                        // library.
                                        // This approach is recommended by QNX, see also:
                                        // http://www.qnx.com/developers/docs/7.0.0/#com.qnx.doc.neutrino.lib_ref/topic/p/posix_spawn.html
                                        constexpr uint32_t TRIALS = 20U;

                                        if(StdReturnType::OK != RobustCall(TRIALS, [&]{
                                            auto spawn_rv = posix_spawn(&childpid, exe_path, &fa, &attr, spawn_parameters.execArgv, spawn_parameters.execEnvVars);
                                            if(0 != spawn_rv)
                                            {
                                                if(errno == EBADF)
                                                {
													// EXPERIMENT!!!! - abort the whole process to force coredump
                                                    // Give whatever it is that has caused a problem, a chance to finish
                                                    usleep(500);
                                                    return StdReturnType::INVALID_STATE;
                                                }
                                                return StdReturnType::GENERAL_ERROR;
                                            }
                                            return StdReturnType::OK;
                                        }))
                                        {
                                            spawn_error = true;
                                        }
                                        if (StdReturnType::OK != log::UnlockLogger())
                                        {
                                            icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                                            return StdReturnType::FATAL_ERROR;
                                        }

                                        if (spawn_error)
                                        {
                                            // posix_spawn() failed
                                            exm::log::Log(exm::Severity::ERROR,
                                                        "AtomicallySpawnProcess() - posix_spawn() for appId = %d and path = %s failed with "
                                                        "errno='%s'",
                                                        static_cast<Integer>(spawn_parameters.appId),
                                                        exe_path,
                                                        strerror(errno));
                                            icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                                            return StdReturnType::FATAL_ERROR;
                                        }

                                        return StdReturnType::OK;
                                    });
        };
        
        TRY(ScopedSetProcessLimits(spawn_parameters.instattr.GetProcessLimits(), lambda));

        // Switch back user groups
        DEBUG_INFO_F(
            "AtomicallySpawnProcess() - posix_spawn() successful for appId = %d, pid = %d, "
            "exe_path = "
            "%s",
            static_cast<Integer>(spawn_parameters.appId),
            childpid,
            exe_path);
    }
    else
    {
        /* Failed to switch the CWD */
        log::Log(Severity::ERROR,
            "AtomicallySpawnProcess() - changing working directory '%s' failed with errno='%s'",
            spawn_parameters.execCwd.AsStr(),
            strerror(errno));
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    // Restore the exm current working directory
    if (0 != chdir(exm_dir))
    {
        log::Log(Severity::ERROR,
            "AtomicallySpawnProcess() - changing working directory '%s' failed with errno='%s'",
            spawn_parameters.execCwd.AsStr(),
            strerror(errno));
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return StdReturnType::GENERAL_ERROR;
    }

    if (StdReturnType::OK != iexecinfo->setPidUnsafe(spawn_parameters.appId, childpid))
    {
        log::Log(Severity::ERROR,
            "AtomicallySpawnProcess() - setPid(%d, %d) failed",
            static_cast<int32_t>(spawn_parameters.appId),
            childpid);
        icriterror.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ProcessDriver::HandleFileAndSpawn(
    spawn_param& spawn_parameters, posix_spawnattr_t& attr, const bool isReporting)
{
    // get the file descriptors and validate
    fds::CloseFileAction close_fa;
    
    auto& envp = exm::utils::PtrToArrayRef(spawn_parameters.execEnvVars);

    // (MAX_FD_PIPE + 1) for NULL termination
    if (StdReturnType::OK
        != iprocfd.GetProcessFd(
            spawn_parameters.appId,
            &envp[spawn_parameters.envCount],
            MAX_FD_PIPE + 1U,
            close_fa))
    {
        log::Log(Severity::ERROR, "HandleFileAndSpawn() - GetProcessFd() failed");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return StdReturnType::GENERAL_ERROR;
    }

    posix_spawn_file_actions_t
        fa; // PRQA S 4101 # This opaque structure defined by Posix can't be explicitly initialized.
            // It will be initialized by posix_spawn_file_actions_init() in FillFileAction().
    if (StdReturnType::OK != FillFileAction(fa, close_fa))
    {
        log::Log(Severity::ERROR, "HandleFileAndSpawn() - FillFileAction() failed");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    
    TRY(AtomicallySpawnProcess(spawn_parameters, attr, fa));

    TRY(PostSpawnConfigAndContinue(spawn_parameters.appId, spawn_parameters.instattr.GetResourceGroupId(), isReporting));

    if (!isReporting)
    {
        if (StdReturnType::OK
            != stateReporter.DirectReportState(
                spawn_parameters.appId, StateNotification::Type::RUNNING))
        {
            log::Log(Severity::ERROR,
                "HandleFileAndSpawn() - DirectReportState(%d, RUNNING) failed",
                static_cast<int32_t>(spawn_parameters.appId));
            icriterror.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
            return StdReturnType::FATAL_ERROR;
        }
    }

    if (0 != posix_spawn_file_actions_destroy(&fa))
    {
        log::Log(Severity::ERROR, "HandleFileAndSpawn() - posix_spawn_file_actions_destroy() failed");
        icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
        return StdReturnType::FATAL_ERROR;
    }
    (void)fa;
    return StdReturnType::OK;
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
    
    char* argv[MAX_ARGS + 2U];               // PRQA S 2410 # Array needed, as ExM is not allowed to use the C++
                                             // STL library
    char* envp[MAX_ENVS + MAX_FD_PIPE + 1U]; // PRQA S 2410 # Array needed, as ExM is not allowed to
                                             // use the C++ STL library
    spawn_param spawn_parameters;
    spawn_parameters.appId = app_id;
    spawn_parameters.envCount = 0U;
    spawn_parameters.execArgv = argv;
    spawn_parameters.execEnvVars = envp;

    utils::ProcessStaticAttributes staticAttr;
    staticAttr.appId = spawn_parameters.appId;
    staticAttr.envCount = 0U;
    staticAttr.argvCount = 0U; 

    staticAttr.execArgv = nullptr;
    staticAttr.execEnvVars = nullptr;

    if (StdReturnType::OK != get_parameters(spawn_parameters, spawn_parameter_attributes, staticAttr))
    {
        log::Log(Severity::ERROR, "get_parameters failed");
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return StdReturnType::GENERAL_ERROR;
    }

    if((spawn_parameters.execArgv != nullptr) && (spawn_parameters.execArgv[0] != nullptr))
    {
        char* slashFinder = strrchr(spawn_parameters.execArgv[0], static_cast<int>('/'));
        if (nullptr == slashFinder)
        {
            log::Log(Severity::ERROR, "cant fetch name from executable path!");
        }
        else
        {
            auto& lastSlash = exm::utils::PtrToArrayRef(slashFinder);
            spawn_parameters.execArgv[0] = (&lastSlash[1]);     // SWS_EM_01072
        }
    }

    // Set up posix spawn attributes
    posix_spawnattr_t attr; // PRQA S 4101 # This opaque structure defined by Posix can't be
                            // explicitly initialized. It will be initialized by
                            // posix_spawnattr_init() in set_spawn_attributes().

    if (StdReturnType::OK != set_spawn_attributes(attr, spawn_parameters.instattr))
    {
        icriterror.report(rep::ICriticalError::CriticalError::GENERAL_ERROR);
        return StdReturnType::GENERAL_ERROR;
    }

    if (isReporting)
    {
        if (stateReporter.PrepareProcess(app_id) != StdReturnType::OK)
        {
            icriterror.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
            return StdReturnType::FATAL_ERROR;
        }
    }

    // lock FDS. will be unlocked after spawn.
    if (StdReturnType::OK != iprocfd.LockServer())
    {
        icriterror.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
        // Note: Don't put any return statement before Server unlock
        // HandleFileAndSpawn is called with mutex lock to protect chdir()
        // will be unlocked after spawn
        if (StdReturnType::OK != chdir_guard.Lock())
        {
            log::Log(Severity::ERROR, "HandleFileAndSpawn:: chdir_guard lock failed!");
        }

        StdReturnType const ret = HandleFileAndSpawn(spawn_parameters, attr, isReporting);
        (void) attr;


        // unlock chdir_guard
        if (StdReturnType::OK != chdir_guard.Unlock())
        {
            log::Log(Severity::ERROR, "HandleFileAndSpawn:: chdir_guard unlock failed!");
        }
        // unlock FDS
        if (StdReturnType::OK != iprocfd.ReleaseServer())
        {
            icriterror.report(rep::ICriticalError::CriticalError::OUT_OF_RESOURCE);
            return StdReturnType::FATAL_ERROR;
        }

        static_cast<void>(spawn_parameters);
        static_cast<void>(attr);
        return ret;
    }
}

StdReturnType
ProcessDriver::FillFileAction(posix_spawn_file_actions_t& fa, const fds::CloseFileAction& close_fa)
{
    StdReturnType ret = StdReturnType::OK;

    if (posix_spawn_file_actions_init(&fa) != 0)
    {
        ret = StdReturnType::FATAL_ERROR;
    }
    else
    {
        // Use fds as an array reference to enable indexing without MISRA warnings
        auto& fds = exm::utils::PtrToArrayRef(close_fa.fds);
        for (uint32_t i = 0U; i < close_fa.n_of_fds; i++)
        {
            if (posix_spawn_file_actions_addclose(&fa, fds[i]) != 0)
            {
                ret = StdReturnType::FATAL_ERROR;
                break;
            }
        }
    }
    return ret;
}

StdReturnType ProcessDriver::terminate(const AppInstId app_id, const bool isReporting)
{
    return sendSignal(app_id, SIGTERM, isReporting);
}

StdReturnType ProcessDriver::terminateForced(const AppInstId app_id, const bool isReporting)
{
    return sendSignal(app_id, SIGKILL, isReporting);
}

StdReturnType ProcessDriver::initAllResourceGroups()
{
    const uint32_t noOfResGrps = iresGrpstatDataAccessor.GetNumberOfResourceGroups();

    //Get and initialize all configured ResourceGroups
    for (uint32_t i = 0U; i < noOfResGrps; i++)
    {
        TRY_MSG(iresGrpstatDataAccessor.GetResourceGroup(i, resGrpDyn[i]), "initAllResourceGroups() - Failed to collect ResourceGroup information from mfe");

        if (resGrpDyn[i].getResGrpName().Eq(utils::MACHINE_RESOURCE_GROUP_NAME))
        {
            // Set runtime id for MachineResourceGroup
            resGrpDyn[i].SetRuntimeId(ResourceGroupDynId::MACHINE_RESOURCEGROUP_DYN_ID);
        }
        else
        {
            TRY_MSG(initResourceGroup(resGrpDyn[i]), "initAllResourceGroups() - Failed to initialize APS partition");
        }
        static_cast<void>(resGrpDyn[i]);
    }

    return StdReturnType::OK;
}

StdReturnType ProcessDriver::initResourceGroupOsService()
{
    TRY(rgroup_mgmt.initApsService(static_cast<int16_t>(iresGrpstatDataAccessor.GetWindowSize())));

    return StdReturnType::OK;
}

StdReturnType ProcessDriver::initResourceGroup(ResourceGroupDyn& rgroup)
{
    if (rgroup_mgmt.ResourceGroupExists(rgroup))
    {
        TRY_MSG(rgroup_mgmt.modifyResourceGroup(rgroup), "initResourceGroup() - Failed to modify APS partition");
    }
    else
    {
        TRY_MSG(rgroup_mgmt.createResourceGroup(rgroup), "initResourceGroup() - Failed to create APS partition");
    }

    return StdReturnType::OK;
}

int32_t ProcessDriver::GetResourceGroupDynIndex(const ResourceGroupId rgroup_id)
{
    for (uint32_t i = 0U; i < iresGrpstatDataAccessor.GetNumberOfResourceGroups(); i++)
    {
        if (resGrpDyn[i].getResourceGroupId() == rgroup_id)
        {
            return static_cast<int32_t>(i);
        }
    }

    return (-1);
}

StdReturnType ProcessDriver::PostSpawnConfigAndContinue(const AppInstId app_id, const ResourceGroupId rgroup_id, const bool app_reporting)
{
    pid_t process_id = 0;
    int32_t app_rgroup_index = GetResourceGroupDynIndex(rgroup_id);

    if (app_rgroup_index < 0)
    {
        log::Log(Severity::ERROR,
            "AtomicallySpawnProcess() - GetResourceGroupDynIndex(%d, %d) failed",
            static_cast<int32_t>(rgroup_id),
            app_id);
        icriterror.report(rep::ICriticalError::CriticalError::SERVICE_ERROR);
        return StdReturnType::FATAL_ERROR;
    }

    TRY(iexecinfo->getPid(app_id, process_id));

    TRY(rgroup_mgmt.assignProcessToResourceGroup(process_id, resGrpDyn[app_rgroup_index]));

    TRY(sendSignal(app_id, SIGCONT, app_reporting));

    return StdReturnType::OK;
}

} // namespace prd
} // namespace exm

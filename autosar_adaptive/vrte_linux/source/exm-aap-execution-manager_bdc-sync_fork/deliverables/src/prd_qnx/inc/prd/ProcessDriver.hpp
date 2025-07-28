//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ProcessDriver.hpp
/// @brief       Spawns and terminates a process under QNX
/// @copyright   Robert Bosch GmbH 2018
/// @author

#ifndef _PROCESSDRIVER_HPP_INCLUDED
#define _PROCESSDRIVER_HPP_INCLUDED

#ifndef __QNX__
#error "Wrong compiler system selected"
#endif

#include "fds/IProcessFd.hpp"
#include "prd/ProcessLimitDriver.hpp"
#include "prd/ResourceGroupMgmt.hpp"
#include "prd_base/ProcessDriverBase.hpp"
#include <spawn.h>
#include "utils/Array.hpp"



namespace exm
{
namespace prd
{
/// @brief ProcessDriver class
///
/// The main job of this class is to start and stop an application.
/// Also track the termination of a process
class ProcessDriver : public ProcessDriverBase
{
public:
    /// @brief Default constructor deleted.
    ProcessDriver() = delete;

    /// @brief Constructor
    /// @param rep      interface to the Error reporter
    /// @param procFd   interface to FDS
    /// @param fdGetter interface to FDS
    /// @param stat     interface to MFE
    ProcessDriver(rep::ICriticalError& rep, fds::IProcessFd& procFd, fds::IFileDescriptor& fdGetter, IExecInstanceStaticDataAccessor& stat, IResourceGroupStaticDataAccessor& resGrpstat);

    /// @brief Virtual destructor
    ~ProcessDriver() override;

    /// @brief No copy constructor needed.
    ProcessDriver(const ProcessDriver&) = delete;

    /// @brief No copy assignment operator needed.
    ProcessDriver& operator=(const ProcessDriver&) = delete;

    // rule of five
    ProcessDriver& operator=(ProcessDriver&&) = delete;
    ProcessDriver(ProcessDriver&&) = delete;

    /// @brief Spawn a process
    ///
    /// @traceid{SWS_EM_01402}@tracestatus{implemented}
    /// @uptrace{RS_EM_00103}
    /// @param[in]   app_id        Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    StdReturnType spawn(const AppInstId app_id, const bool isReporting) override;

    /// @brief Terminate a process
    ///
    /// @traceid{SWS_EM_01055}@tracestatus{implemented}
    /// @uptrace{RS_EM_00103}
    /// @param[in]   app_id        Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
     StdReturnType terminate(const AppInstId app_id, const bool isReporting) override;

     /// @brief Kill a process
     /// @param[in]   app_id        Instance Id of Application
     /// @param[in]   isReporting   Application Reporting flag
     /// @return  StdReturnType
     /// @retval  OK                OK
     /// @retval  GENERAL_ERROR     Error occurred
     StdReturnType terminateForced(const AppInstId app_id, const bool isReporting) override;

     /// @brief Transfers the generic CloseFileAction into a posix_spawn_file_actions_t
     /// @param[out] fa Posix file action structure
     /// @param[in]  close_fa Generic close file action provided by the file descriptor server.
     /// @return     StdReturnType
     /// @retval  OK                OK
     /// @retval  GENERAL_ERROR     Error occurred
     static StdReturnType FillFileAction(posix_spawn_file_actions_t& fa, const fds::CloseFileAction& close_fa);

     /// @brief Initializes and configures the resource group managament within the Operating System
     /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    StdReturnType initResourceGroupOsService() override;

    /// @brief Initializes the configured ResourceGroups within the Operating System
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
     StdReturnType initAllResourceGroups() override;

 private:
     /// @brief variable to hold exm directory
     char exm_dir[DIR_SIZE];
     ResourceGroupDyn resGrpDyn[utils::MAX_RESOURCE_GROUP]; ///< @Resource group information
     ResourceGroupMgmt rgroup_mgmt;                         ///< @Resource group management

     /// @brief Initializes and sets the posix_spawn() attributes
     /// @param[out] spawn_attributes posix_spawn() attributes to set (it must be uninitialized!).
     /// @param[in] inst_attributes attributes provided by the confiuration.
     /// @return  StdReturnType
     /// @retval  OK for success, all other values for error
     StdReturnType set_spawn_attributes(posix_spawnattr_t& spawn_attributes, utils::ExecInstanceAttr& inst_attributes);
     StdReturnType set_spawn_attributes_security(posix_spawnattr_t& spawn_attributes, utils::ExecInstanceAttr& inst_attributes);

     /// @brief Initializes the configured ResourceGroup within the Operating System
     /// @param[in] rgroup ResourceGroup to be configured
     /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
     StdReturnType initResourceGroup(ResourceGroupDyn& rgroup);

     /// @brief Atomically spawns the process. Make sure everything is set up
     ///        properly before.
     ///
     /// @traceid{SWS_EM_01012}@tracestatus{implemented}
     /// @uptrace{RS_EM_00010}
     /// @traceid{SWS_EM_01072}@tracestatus{implemented}
     /// @uptrace{RS_EM_00010}
     /// @traceid{SWS_EM_01078}@tracestatus{implemented}
     /// @uptrace{RS_EM_00010}
     /// @param[in]   spawn_parameters   Spawn parameters of the Application
     /// @param[in]   attr               posix_spawn() attributes
     /// @param[in]   fa                 The file actions to execute when
     ///                                 spawning the process
     /// @return  StdReturnType
     /// @retval  OK for success, all other values for error
     /// @attention This method must be called under the file descriptor server lock!
     StdReturnType AtomicallySpawnProcess(spawn_param& spawn_parameters, posix_spawnattr_t& attr, posix_spawn_file_actions_t& fa);

     /// @brief Terminate a process
     ///
     /// @traceid{SWS_EM_01402}@tracestatus{implemented}
     /// @uptrace{RS_EM_00103}
     /// @param[in]   spawn_parameters   Spawn parameters of the Application
     /// @param[in]   attr               posix_spawn() attributes
     /// @param[in]   isReporting        true if the Process to be spawned is reporting
     /// @return  StdReturnType
     /// @retval  OK for success, all other values for error
     /// @attention This method must be called under the file descriptor server lock!
     StdReturnType HandleFileAndSpawn(spawn_param& spawn_parameters, posix_spawnattr_t& attr, const bool isReporting);

/// @brief Scoped function for setting supplementary groups of a process, spawning the process and resetting the supplementary groups of the Execution Manager
/// @param[in]   spawnparameters    Spawn parameters of the Application
/// @param[in]   func               Scoped function, in this case: posix_spawn
/// @return  StdReturnType
/// @retval  OK for success, all other values for error
#ifdef __QNX__
    template <typename F>
    StdReturnType ScopedSetGroups(spawn_param& spawnparameters, F func)
    {
        StdReturnType result = StdReturnType::FATAL_ERROR;

        utils::Credentials::Groups& group = spawnparameters.instattr.get_glist();
        const Integer no_of_groups = static_cast<Integer>(spawnparameters.instattr.get_ngroups());
        if (no_of_groups != 0) // Not covered: In reality only two branches are existing, both of which are executed
        {
            // Switch user groups for application
            if (0 != setgroups(no_of_groups, group.data())) // Not covered: In reality only two branches are existing, both of which are executed
            {
                // setgroups() failed
                log::AppLog(Severity::ERROR,
                    spawnparameters.appId,
                    "setgroups() failed with errno='%s'",
                    strerror(errno));
                result = StdReturnType::FATAL_ERROR;
            }
            else
            {
                result = func();
            }

            // Switch user groups back for exm
            if (0 != setgroups(static_cast<Integer>(exm_credentials.getNgroups()), exm_credentials.getGlist().data())) // Not covered: In reality only two branches are existing, both of which are executed
            {
                // setgroups() failed
                log::AppLog(Severity::ERROR,
                    spawnparameters.appId,
                    "setgroups() failed with errno='%s'",
                    strerror(errno));
                icriterror.report(rep::ICriticalError::CriticalError::POSIX_ERROR);
                result = StdReturnType::FATAL_ERROR;
            }
        }
        else
        {
            result = func();
        }

        return result;
    }
#endif

    /// @brief Retry a function call until it succeeds
    /// @param[in]   max_trials    Max number of trials. If this is exceeded, RobustCall() will return an error.
    /// @param[in]   func          The function that needs to be made robust. If StdReturnType::INVALID_STATE is returned, then we retry.
    ///                            If not, we return and propagate the returned value.
    /// @return  StdReturnType
    /// @retval  OK for success, all other values for error
    template <typename F>
    static StdReturnType RobustCall(const uint32_t max_trials, F func)
    {
        auto result = StdReturnType::GENERAL_ERROR;
        uint32_t trials = 0U;

        while(trials < max_trials)
        {
            result = func();
            if(StdReturnType::INVALID_STATE != result)
            {
                break;
            }

            trials++;
        }

        return result;
    }

    /// @brief Scoped function for setting process limits, calling a function and restoring the process limits of the execution manager
    /// @param[in]   func   Scoped function
    /// @return  StdReturnType
    /// @retval  OK for success, all other values for error
    template <typename F>
    static StdReturnType ScopedSetProcessLimits(const utils::ProcessLimits& plimits, F func)
    {
        StdReturnType result = StdReturnType::FATAL_ERROR;
        ProcessLimitDriver limitDriver;
        utils::ProcessLimits elimits;

        TRY_MSG(limitDriver.GetProcessLimits(elimits), "ScopedSetProcessLimits() - Failed to get exm process limits");

        TRY_MSG(limitDriver.SetProcessLimits(plimits), "ScopedSetProcessLimits() - Failed to set process limits");

        // Call scoped function
        result = func();

        TRY_MSG(limitDriver.SetProcessLimits(elimits), "ScopedSetProcessLimits() - Failed to restore exm process limits");

        return result;
    }

    /// @brief Perform post spawn Process configuration and continue Process execution
    /// @param[in] AppInstId Application id
    /// @param[in] ResourceGroupId ResourceGroup id
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    StdReturnType PostSpawnConfigAndContinue(const AppInstId app_id, const ResourceGroupId rgroup_id, const bool app_reporting);

    /// @brief Get ResourceGroupDyn index for a given ResourceGroupId
    /// @param[in]  ResourceGroupId Resource group id
    /// @param[out] Reference to ResourceGroupDyn
    /// @retval  -1 if no corresponding ResourceGroupDyn exists
    int32_t GetResourceGroupDynIndex(const ResourceGroupId rgroup_id);
};
}
}

#endif

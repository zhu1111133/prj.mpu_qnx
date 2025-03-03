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

/// @file        ProcessDriver.hpp
/// @brief       Spawns and terminates a process under Linux
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#ifndef _PROCESSDRIVER_HPP_INCLUDED
#define _PROCESSDRIVER_HPP_INCLUDED

#ifndef __linux__
#error "Wrong compiler system selected"
#endif

#include "prd_base/ProcessDriverBase.hpp"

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
    using ProcessDriverBase::ProcessDriverBase;

    /// @brief Virtual destructor
    ~ProcessDriver() override = default;

    // rule of five
    ProcessDriver(const ProcessDriver&) = delete;
    ProcessDriver(ProcessDriver&&) = delete;
    ProcessDriver& operator=(const ProcessDriver&) = delete;
    ProcessDriver& operator=(ProcessDriver&&) = delete;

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
    /// @param[in]   appId         Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    StdReturnType terminate(const AppInstId appId, const bool isReporting) override;

    /// @brief Kill a process
    /// @param[in]   appId         Instance Id of Application
    /// @param[in]   isReporting   Application Reporting flag
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    StdReturnType terminateForced(const AppInstId appId, const bool isReporting) override;

    /// @brief Initializes and configures the resource group managament within the Operating System
    /// -------------- added by PiNTeam, since missing implementation on Linux class --------------
    /// -------------- the Base class returns a GENERAL_ERROR if no implementation here------------
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    StdReturnType initResourceGroupOsService() override;

    /// @brief Initializes the configured ResourceGroups within the Operating System
    /// -------------- added by PiNTeam, since missing implementation on Linux class --------------
    /// -------------- the Base class returns a GENERAL_ERROR if no implementation here------------
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    StdReturnType initAllResourceGroups() override;

private:
    /// @brief Initialize child and call exec
    ///
    /// @traceid{SWS_EM_01012}@tracestatus{implemented}
    /// @uptrace{RS_EM_00010}
    /// @traceid{SWS_EM_01078}@tracestatus{implemented}
    /// @uptrace{RS_EM_00010}
    /// @param[in]  spawn_parameters    Spawn parameters of the Application
    /// @return  void
    void init_child_and_exec(spawn_param& spawn_parameters);

    /// @brief Applies the process limits
    /// Currently supported limits: HEAP Memory, System Memory, RAM Memory, CPU time
    /// In case the configured limit for HEAP, System or RAM is below the needed one for the process, it will not spawn
    /// Both hard and soft limits for process are set to the same limit currently
    /// @traceid{SWS_EM_02102}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02106}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02107}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02108}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02103}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @param[in]  plimits Process limits containing pushed limits
    /// @return  StdReturnType
    /// @retval  OK                OK
    /// @retval  GENERAL_ERROR     Error occurred
    static StdReturnType configureLimits(const utils::ProcessLimits& plimits);
};

} // namespace prd
} // namespace exm

#endif

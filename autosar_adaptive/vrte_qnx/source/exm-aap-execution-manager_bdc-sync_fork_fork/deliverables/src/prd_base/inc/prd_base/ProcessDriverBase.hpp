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

/// @file        ProcessDriverBase.hpp
/// @brief       Base class that tracks the termination and internal state of process
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#ifndef _PROCESSDRIVERBASE_HPP_INCLUDED
#define _PROCESSDRIVERBASE_HPP_INCLUDED

#include "apl/IProcess.hpp"
#include "apl/IExecutor.hpp"
#include "rep/ICriticalError.hpp"
#include "prd_base/ExecInfo.hpp"
#include "prd_base/IExecInstanceStaticDataAccessor.hpp"
#include "prd_base/IResourceGroupStaticDataAccessor.hpp"
#include "fds/IProcessFd.hpp"
#include "fds/IFileDescriptor.hpp"
#include "prd_base/StateReporter.hpp"

#include "utils/Thread.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/Types.hpp"
#include "utils/ISecurityPolicy.hpp"
#include "utils/Credentials.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/String.hpp"
#include "prd_base/ArgumentsAndEnvVarsList.hpp"

namespace exm
{
namespace prd
{
using pathString = utils::String<utils::MAX_LENGTH_OF_PATH>;
using cwdString = utils::String<utils::MAX_DIR_SIZE>;
/// @brief class that holds the parameters for spawning
class spawn_param
{
public:
    /// @brief Destructor
    ~spawn_param()
    {
        execArgv = nullptr;
        execEnvVars = nullptr;
    }
    // rule of five
    spawn_param() = default;
    spawn_param(const spawn_param&) = default;
    spawn_param(spawn_param&&) = default;
    spawn_param& operator=(const spawn_param&) = default;

    AppInstId appId{};              ///< Application instance Id
    pathString execPath{};          ///< Path to the application
    cwdString execCwd{};            ///< Working directory of the application
    const char** execArgv{nullptr}; ///< Arguments of the application instance
    const char** execEnvVars{nullptr};
    uint32_t envCount{}; ///< Environment variables of the application instance                             ///< Number of environment
                         ///< variables of the application instance
    utils::ExecInstanceAttr instattr{}; ///< Execution instance attribute
};
/// @brief Structure that holds the attributes of the parameters for spawning
/* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "wi 45913 - The coding rule mentions a constructor of a class, not
 * mentioning struct.", false); */
struct spawn_param_attr
{
    size_t appCwdsize;     ///< Size of the Working directory of the application
    uint8_t max_arguments; ///< Maximum number of arguments
    uint8_t max_envvars;   ///< Maximum number of environment variables
};



/// @brief ProcessDriverBase class
///
/// The main job of this class is to start and stop an application.
/// Also track the termination of a process
/* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class ProcessDriverBase : public apl::IExecutor, public utils::IThread
{
protected:
    utils::Thread thterm;                                      ///< @brief thread object for tracking termination
    ExecInfo execinfo;                                         ///< @brief interface to ExecInfo
    StateReporter stateReporter;                               ///< @brief interface to StateReporter
    fds::IProcessFd& iprocfd;                                  ///< @brief interface to FDS
    IExecInstanceStaticDataAccessor& istatDataAccessor;        ///< @brief interface to MFE
    IResourceGroupStaticDataAccessor& iresGrpstatDataAccessor; ///< @brief interface to MFE
    std::atomic<bool> cancelTerminationTracking;               ///< @brief Flag whether Cancel termination tracking is active
    IExecInfo* iexecinfo;                                      ///< @brief pointer to IExecInfo interface
    utils::Mutex chdir_guard;                                  ///< @brief Guard for chdir
    utils::ISecurityPolicy* secpol;                            ///< @brief Pointer to the security policy driver realization
    utils::SchedulingParameters exm_sched_param;               ///< @brief Scheduling parameters of the ExM
    utils::Credentials exm_credentials;                        ///< @brief Credentials of the Execution Manager

    /// @brief common function to be used by terminate() and terminateForced()
    /// @param[in]  appid       Application instance Id
    /// @param[in]  signo       Signal to terminate application instance
    /// @param[in]  isReporting Flag if application reports its Execution State
    /// @return  StdReturnType
    StdReturnType sendSignal(const AppInstId appId, Integer signo, const bool isReporting);

    /// @brief Direct a signal to be sent to the process specified by pid.
    /// @param[in] pid     PID of the process
    /// @param[in] signo   signal to send
    /// @return StdReturnType::OK for success, StdReturnType::FATAL_ERROR in case error scenarios
    StdReturnType directSendSignal(const pid_t pid, Integer signo);

    /// @brief common function to be used by spawn() for all OS specific ProcessDriver classes
    /// @param[out] spawn_parameters            Spawn parameters
    /// @param[out] staticAttr                  Process static attributes
    /// @param[out] listEnvAndArg               Defining the envVars/options structure
    /// @return  StdReturnType
    StdReturnType get_parameters(
            spawn_param& spawn_parameters, utils::ProcessStaticAttributes& staticAttr, ListEnvVariablesAndArguments& listEnvAndArg);

    /// @brief Function which is called by get_parameters() to get the static attributes of the process
    /// @param[in]  spawn_param                spawn parameters
    /// @param[out] process_attributes         The attributes of the process associated with the appid
    /// @param[out] listEnvAndArg               Defining the envVars/options structure
    /// @return  StdReturnType
    StdReturnType fill_spawn_param(
            spawn_param& spawn_parameters, utils::ProcessStaticAttributes& attr, ListEnvVariablesAndArguments& listEnvAndArg);

    /// @brief Initializes and configures the resource group managament within the Operating System
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    virtual StdReturnType initResourceGroupOsService(); // PRQA S 2127 #This provides default initialization and configuration for resource
                                                        // grp mgmnt, hence not pure virtual.

    /// @brief Initializes the configured ResourceGroups within the Operating System
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    virtual StdReturnType
    initAllResourceGroups(); // PRQA S 2127 #This provides default initialization of the configured resource groups, hence not pure virtual.

    /// @brief Initializes the ResourceGroups
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case error scenarios
    StdReturnType initResourceGroups();

    /// @brief function that handles the termination of processes. Is called by the routine()
    /// function.
    ///
    /// @traceid{SWS_EM_01404}@tracestatus{implemented}
    /// @uptrace{RS_EM_00103}
    /// @uptrace{RS_EM_00011}
    /// @param[in]  info     Signal information
    /// @param[in]  appid    Application instance ID
    void handleTermination(siginfo_t& info, AppInstId& appid);

    /// @brief Get the scheduling parameters of the Execution Manager
    ///  @brief to be used as default parameters for Processes which do not have an explicit scheduling set
    /// @param      none
    /// @return    StdReturnType::OK  if all conditions pass, else return error and exit scope
    StdReturnType getSchedulingParams();

public:
    rep::ICriticalError& icriterror; ///< @brief interface to error reporting
    apl::IProcess* iprocess;         ///< @brief pointer to IProcess interface
    StdReturnType retThread;         ///< @brief return value of thread used for tracking termination

    /// @brief Default constructor deleted.
    ProcessDriverBase() = delete;

    /// @brief Constructor
    /// @param repRef   interface to the Error reporter
    /// @param procFd   interface to FDS
    /// @param fdGetter interface to FDS
    /// @param stat     interface to MFE
    /// @param resGrpstat     interface to MFE
    ProcessDriverBase(
            rep::ICriticalError& repRef,
            fds::IProcessFd& procFd,
            fds::IFileDescriptor& fdGetter,
            IExecInstanceStaticDataAccessor& stat,
            IResourceGroupStaticDataAccessor& resGrpstat);

    /// @brief Virtual destructor
    ~ProcessDriverBase() override = default;

    /// @brief No copy constructor needed.
    ProcessDriverBase(const ProcessDriverBase&) = delete;

    /// @brief No copy assignment operator needed.
    ProcessDriverBase& operator=(const ProcessDriverBase&) = delete;

    // rule of five
    ProcessDriverBase(ProcessDriverBase&&) = delete;
    ProcessDriverBase& operator=(ProcessDriverBase&&) = delete;

    void routine() override; ///< @brief track the termination of process

    /// @warning The provided `iproc` needs to outlive the thread started here.
    /// Make sure `cancel` and `join` are called before the lifetime of the
    /// `iproc` ends.
    StdReturnType start(exm::apl::IProcess* proc,
                        utils::ISecurityPolicy* secpol_); ///< @brief called from ExM startup sequence
    StdReturnType join();                                 ///< @brief join all the threads created by PRD
    StdReturnType cancel();                               ///< @brief cancel all the threads created by PRD
};
} // namespace prd
} // namespace exm

#endif

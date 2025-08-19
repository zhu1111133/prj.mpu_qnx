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

/// @file        ApplicationInstance.hpp
/// @brief       Abstract interface between APL and PRT
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#ifndef APPLICATIONINSTANCE_HPP_
#define APPLICATIONINSTANCE_HPP_

#include "ProcessStateNotifier.hpp"
#include "apl/IAppInstPropertiesAccessor.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "apl/IProcess.hpp"
#include "utils/ITimeoutNotificator.hpp"

#include "utils/Dependency.hpp"
#include "apl/ApplicationLauncherConfig.hpp"
#include "apl/IOperation.hpp"
#include "utils/AppContainer.hpp"
#include "utils/AppInstId.hpp"
#include "utils/ApplicationInfo.hpp"
#include "utils/Mutex.hpp"
#include "utils/MutexGuard.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/FuncGroupId.hpp"

namespace exm
{

// Forward declaration
namespace utils
{
class ITimeoutServer;
}

namespace apl
{

// Forward declarations
class Notifiers;
class AplAccessor;

/// @brief Manages the instance of an application
class ApplicationInstance : public utils::AppContainerElement
{
public:
    /// @brief State of an ApplicationInstance.
    enum class State : uint8_t
    {
        IDLE = 0,     ///< ApplicationInstance is idle (not started).
        STARTING,     ///< ApplicationInstance is starting (not yet spawned).
        INITIALIZING, ///< ApplicationInstance is initializing (spawned, still didn't report
                      ///< running).
        RUNNING,      ///< ApplicationInstance is running (spawned, reported running).
        TERMINATING,  ///< ApplicationInstance is terminating (spawned, SIGTERM sent by Execution Management).
        TERMINATED    ///< ApplicationInstance is terminated (stopped).
    };

    static const char* state_to_string(const State state)
    {
        const char* ret = nullptr; // PRQA S 2981 # Keeping initialisation (as suggested by QAC) else
                                   // level 8 warning( PRQA 4101) will be introduced.
        switch (state)
        {
            case State::IDLE:
            {
                ret = "IDLE";
            }
            break;
            case State::STARTING:
            {
                ret = "STARTING";
            }
            break;
            case State::INITIALIZING:
            {
                ret = "INITIALIZING";
            }
            break;
            case State::RUNNING:
            {
                ret = "RUNNING";
            }
            break;
            case State::TERMINATING:
            {
                ret = "TERMINATING";
            }
            break;
            case State::TERMINATED:
            {
                ret = "TERMINATED";
            }
            break;
            default:
            {
                ret = "unknwown state";
            }
            break;
        }

        return ret;
    }

    /// @brief Constructor
    ///
    /// @traceid{SWS_EM_01002}@tracestatus{implemented}
    /// @uptrace{RS_EM_00103}
    ApplicationInstance();

    /// @brief Destructor
    ~ApplicationInstance() override = default;

    /// @brief No copy constructor needed.
    ApplicationInstance(const ApplicationInstance&) = delete;

    /// @brief No copy assignment operator needed.
    ApplicationInstance& operator=(const ApplicationInstance&) = delete;

    // rule of five
    ApplicationInstance(ApplicationInstance&&) = delete;
    ApplicationInstance& operator=(ApplicationInstance&&) = delete;

    /// @brief See also utils::AppContainerElement.
    /// @param app_id_  Application ID
    /// @return TRUE/FALSE
    bool isMatching(const AppInstId app_id_) override;

    /// @brief See also utils::AppContainerElement.
    /// @param app_id_  Application ID
    void setAppId(const AppInstId app_id_) override;

    /// @brief Get state of this ApplicationInstance.
    /// @return State enumeration.
    State GetState() const;

    /// @brief Initiates the start of an ApplicationInstance.
    /// @param[in] notificator  Where to notify when completed
    /// @param[in] notifiers    Where to store the notificator
    /// @param accessor     ApplicationLauncher interface accessor
    /// @param[in] operation    Operation assigned to this Application
    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType
    initiateStart(IAppInstanceLauncherNotificator* const notificator, Notifiers& notifiers, AplAccessor& accessor, IOperation& operation);

    /// @brief Initiates the start of unexpected termination checking for an ApplicationInstance.
    /// @param[in]   notificator     Where to notify when completed
    /// @param[in]   notifiers       Where to store the notificator
    /// @param[in]   accessor        ApplicationLauncher interface accessor
    /// @param[in]   operation       Operation assigned to this Application
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType InitiateCheckingForUnexpectedTermination(
            IAppInstanceLauncherNotificator* const notificator, Notifiers& notifiers, AplAccessor& accessor, IOperation& operation);

    /// @brief Initiates the stop of an ApplicationInstance.
    /// @param[in] notificator  Where to notify when completed
    /// @param[in] notifiers    Where to store the notificator
    /// @param accessor     ApplicationLauncher interface accessor
    /// @param[in] operation    Operation assigned to this Application
    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType
    initiateStop(IAppInstanceLauncherNotificator* const notificator, Notifiers& notifiers, AplAccessor& accessor, IOperation& operation);

    /// @brief Changes the state of an ApplicationInstance.
    /// @traceid{SWS_EM_02245}@tracestatus{implemented}
    /// @traceid{SWS_EM_01051}@tracestatus{implemented}
    /// @uptrace{RS_EM_00100}
    /// @param ReportedState  Reported state by the lower layer
    /// @param status         Status of the termination (if applicable)
    /// @param errorinfo      Debug info if the status is failed (if applicable)
    /// @param notifiers      Where to store the notificator
    /// @param accessor       ApplicationLauncher interface accessor
    /// @param operation      Operation assigned to this Application

    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType ChangeState(
            const State ReportedState,
            const IProcess::AppTermState status,
            const siginfo_t* const errorinfo,
            Notifiers& notifiers,
            AplAccessor& accessor,
            IOperation& operation);

    /// @brief Notfies a timeout
    /// @traceid{SWS_EM_02258}@tracestatus{implemented}
    /// @traceid{SWS_EM_02312}@tracestatus{implemented}
    /// @traceid{SWS_EM_02255}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param accessor         ApplicationLauncher interface accessor
    /// @param operation        Operation assigned to this Application
    void TimeoutNotification(AplAccessor& accessor, IOperation& operation);

    /// @brief  Get Application id
    /// @return Application ID
    AppInstId GetAppId();

    /// @brief Set the process Notifier
    /// @param[in] proc_notifier_  pointer to process notifier
    void SetProcessNotifier(exm::psn::ProcessStateNotifier* proc_notifier_);

    /// @brief   Check Role identifier
    /// @retval  true Role is PHM
    /// @retval  false Role is not PHM
    bool checkAppRolePHM();

private:
    /// @brief Enumeration used for returning if start/stop is possible.
    enum class PossibleRetType : uint8_t
    {
        POSSIBLE = 0,     ///< It is possible to start/stop the application, all dependencies are resolved.
        NOT_YET_POSSIBLE, ///< It is not yet possible to start/stop the application, not all
                          ///< dependencies are resolved.
    };

    /// @brief Initiates the start operation of an ApplicationInstance (internal).
    ///        This will manage the current operation and call the initiateStartInternal() method
    ///        which will do the actual start initiation.
    /// @param notificator        Where to notify when completed
    /// @param notifiers          Where to store the notificator
    /// @param accessor           ApplicationLauncher interface accessor
    /// @param operation          Operation assigned to this Application
    /// @return StdReturnType::OK success, else an error occurred.
    /// @attention This method is not reentrant! It must be protected by the #guard mutex.
    StdReturnType initiateStartOperation(
            IAppInstanceLauncherNotificator* const notificator, Notifiers& notifiers, AplAccessor& accessor, IOperation& operation);

    /// @brief Initiates the start of an ApplicationInstance (internal).
    /// @param notifiers      Where to store the notificator
    /// @param accessor       ApplicationLauncher interface accessor
    /// @param operation      Operation assigned to this Application
    /// @return StdReturnType::OK success, else an error occurred.
    /// @attention This method is not reentrant! It must be protected by the #guard mutex.
    StdReturnType initiateStartInternal(Notifiers& notifiers, AplAccessor& accessor, IOperation& operation);

    /// @brief Initiates the stop of an ApplicationInstance (internal).
    /// @param notifiers          Where to store the notificator
    /// @param accessor           ApplicationLauncher interface accessor
    /// @param operation          Operation assigned to this Application
    /// @param previous_operation Previous operation, just before the stop initiation
    /// @return StdReturnType::OK success, else an error occurred.
    /// @attention This method is not reentrant! It must be protected by the #guard mutex.
    StdReturnType initiateStopInternal(
            Notifiers& notifiers,
            AplAccessor& accessor,
            const IOperation::Type previous_operation,
            IOperation& operation);

    /// @brief Set an Process in the initializing state if possible. This method can be used in a
    /// multi-threaded context.
    /// @param notifiers          Where to store the notificator
    /// @param accessor           ApplicationLauncher interface accessor
    /// @param operation          Operation assigned to this Application
    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType initializeIfPossible(Notifiers& notifiers, AplAccessor& accessor, IOperation& operation);

    /// @brief Set an Process in the initializing state if possible.
    /// @param notifiers          Where to store the notificator
    /// @param accessor           ApplicationLauncher interface accessor
    /// @param operation          Operation assigned to this Application
    /// @return StdReturnType::OK success, else an error occurred.
    /// @attention This method is not reentrant! It must be protected by the #guard mutex.
    /// @traceid{SWS_EM_01001}
    /// @uptrace{RS_EM_00100}
    StdReturnType initializeIfPossibleInternal(Notifiers& notifiers, AplAccessor& accessor, IOperation& operation);

    /// @brief Reads the MFE configuration.
    /// @param accessor ApplicationLauncher interface accessor
    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType accessAppConfig(AplAccessor& accessor);

    /// @brief Change the state of this ApplicationInstance to RUNNING.
    /// @param notifiers      Where to store the notificator
    /// @param accessor           ApplicationLauncher interface accessor
    /// @param operation      Operation assigned to this Application
    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType ChangeStateToRunning(Notifiers& notifiers, AplAccessor& accessor, IOperation& operation);

    /// @brief Change the state of this ApplicationInstance to TERMINATING.
    /// @param operation      Operation assigned to this Application
    /// @param accessor           ApplicationLauncher interface accessor
    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType ChangeStateToTerminating(IOperation& operation, AplAccessor& accessor);

    /// @brief Change the state of this ApplicationInstance to IDLE
    /// @param notifiers      Where to store the notificator
    /// @param accessor       ApplicationLauncher interface accessor
    /// @param operation      Operation assigned to this Application
    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType ChangeStateToIdle(Notifiers& notifiers, AplAccessor& accessor, IOperation& operation);

    /// @brief Change the state of this ApplicationInstance to TERMINATED
    ///
    /// The Terminated Process State shall apply after the process has terminated
    /// and the process resources have been freed.
    /// @traceid{SWS_EM_01006}
    /// @uptrace{RS_EM_00103}
    /// @uptrace{RS_EM_00011}
    /// @param notifiers      Where to store the notificator
    /// @param accessor       ApplicationLauncher interface accessor
    /// @param operation      Operation assigned to this Application
    /// @param status         Status of the termination (if applicable)
    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType
    ChangeStateToTerminated(Notifiers& notifiers, AplAccessor& accessor, IOperation& operation, const IProcess::AppTermState status);

    /// @brief Try to go to the INITIALIZING state from the STARTING state.
    /// @param[in] accessor   AplAccessor
    /// @return PossibleRetType::POSSIBLE No error occurred, it was possible to go to the INITIALIZING state.
    /// @return PossibleRetType::NOT_YET_POSSIBLE No error occurred, but it was not possible to go to the INITIALIZING state, because some
    /// dependencies are still not fulfilled.
    /// @traceid{SWS_EM_01001}
    /// @uptrace{RS_EM_00100}
    PossibleRetType setStateInitializingIfPossible(AplAccessor& accessor);

    /// @brief Checks if the Process can be terminated.
    /// @param  operation                               Operation assigned to this Application
    /// @return PossibleRetType::POSSIBLE               No error occurred, it was possible to terminate the application.
    /// @return PossibleRetType::NOT_YET_POSSIBLE       No error occurred, but it was not possible to terminate the application, because
    /// some dependencies are still not fulfilled.
    PossibleRetType TerminateIs(IOperation& operation);

    /// @brief  Terminates the Process if possible.
    /// @param  accessor                                ApplicationLauncher interface accessor
    /// @param  operation                               Operation assigned to this Application
    /// @param  previous_operation                      Previous operation, just before the stop initiation
    /// @return StdReturnType::OK success, else an error occurred.
    StdReturnType terminateIfPossible(AplAccessor& accessor, IOperation& operation, const IOperation::Type previous_operation);

    // Commented As a part of SCA fix as this method is neither defined nor used.
    /// @brief Initiates the "start timeout" of an Operation object, if needed. The timeout start will be skipped if the application is not
    /// reporting.
    /// @param accessor       ApplicationLauncher interface accessor
    /// @param operation      Operation assigned to this Application
    /// @return StdReturnType. If FATAL_ERROR is returned, then a critical error shall be reported.
    // StdReturnType Initiate_StartTimeout(AplAccessor& accessor, IOperation& operation);

    /// @brief Returns true if a one shot Process is terminated.
    static bool oneShotProcessIsTerminated(const bool isOneShot, const bool isSelfTerminated, const State state);

    /// @brief Reports the changed process state to PHM via shared memory
    /// @param[in] id Application Id for which we report.
    /// @param[in] processStateId State to report.
    /// @param[in] funcGroupId Function group ID
    /// @param[in] funcGroupStateId Function group state ID
    /// @return StdReturnType
    StdReturnType notifyProcessUpdate(
            int16_t id, exm::apl::ApplicationInstance::State processStateId, int16_t funcGroupId, int16_t funcGroupStateId) const;

    utils::Mutex guard; ///< Guard for this ApplicationInstance.

    uint32_t nOfDependencies;                                               ///< Number of dependencies of this Process
    uint32_t nOfResolvers;                                                  ///< Number of resolvers of this Process
    ApplicationInstance* dependencies[MAX_SUPPORTED_DEPENDENCIES];          ///< Array of dependencies of this Process
    ApplicationInstance* resolvers[MAX_SUPPORTED_RESOLVERS];                ///< Array of resolvers of this Process
    exm::utils::DependencyType dependencyTypes[MAX_SUPPORTED_DEPENDENCIES]; ///< Array of dependency type of this Process
    exm::utils::DependencyType resolverTypes[MAX_SUPPORTED_RESOLVERS];      ///< Array of resolver type of this Process

    AppInstId app_id;               ///< App id of this ApplicationInstance.
    utils::ApplicationInfo appInfo; ///< App info of this ApplicationInstance.
    std::atomic<State> state;       ///< State of this ApplicationInstance.
                                    ///< State references and write exclusivity are root-dependent, 
                                    ///< so state itself is kept as an atomic type to prevent double locking.
    bool restartFlag;               ///< This ApplicationInstance needs to be restarted after it stopped. This
                                    ///< flag gets cleared after the re-start.
    bool isSelfTerminated;          ///< Flag that retains if a Process has self-terminated. This gets
                                    ///< cleared after a stop request.
    bool dependencyErrorOcurred;    ///< Flag to confirm Dependency error
    bool doDependencyCheck;         ///<  Flag to start Dependency error
    bool currentlyBeingRestarted;
    bool termForceFlag; ///< Flag that retains if a process should be terminated with SIGKILL.

    exm::psn::ProcessStateNotifier* proc_notifier; ///< Pointer to process state notifier instantiated in ApplicationLauncher
};
} // namespace apl
} // namespace exm

#endif

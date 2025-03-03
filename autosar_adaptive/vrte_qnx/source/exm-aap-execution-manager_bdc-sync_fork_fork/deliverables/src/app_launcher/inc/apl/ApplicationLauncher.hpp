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

/// @file        ApplicationLauncher.hpp
/// @brief       interface between APL and PRT
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      Arnaud Riess

#ifndef APPLICATIONLAUNCHER_HPP_
#define APPLICATIONLAUNCHER_HPP_

// interfaces
#include "apl/IAppInstPropertiesAccessor.hpp"
#include "apl/IAppInstanceLauncher.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "apl/IProcess.hpp"
#include "ProcessStateNotifier.hpp"
// classes
#include "apl/AplAccessor.hpp"
#include "apl/Operation.hpp"
#include "apl/ApplicationInstance.hpp"
#include "utils/AppContainer.hpp"
#include "SesReporter.hpp"

namespace exm
{
namespace apl
{

///  @brief    Main APL class
 /* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "WI 48449 - The class from which it is inherited is not recognized as an interface class.", false) */
class ApplicationLauncher : public IAppInstanceLauncher, public IProcess, public utils::ITimeoutNotificator
{
public:
    /// @brief Default constructor deleted.
    ApplicationLauncher() = delete;

    /// @brief Constructor
    /// @param[in] propertiesAccessor_ Reference to the an object that provides IAppInstPropertiesAccessor.
    /// @param[in] executor_           Reference to the an object that provides IExecutor.
    /// @param[in] criticalError_      Reference to the an object that provides rep::ICriticalError.
    /// @param[in] appError_           Reference to the an object that provides rep::IApplicationError.
    /// @param[in] timeoutServer_      Reference to the an object that provides utils::ITimeoutServer.
    ApplicationLauncher(
            IAppInstPropertiesAccessor& propertiesAccessor_,
            IExecutor& executor_,
            rep::ICriticalError& criticalError_,
            rep::IApplicationError& appError_,
            utils::ITimeoutServer& timeoutServer_,
            ses::SesReporter& sesRep_);

    /// @brief Destructor
    ~ApplicationLauncher() override = default;

    /// @brief No copy constructor needed.
    ApplicationLauncher(const ApplicationLauncher&) = delete;

    /// @brief No copy assignment operator needed.
    ApplicationLauncher& operator=(const ApplicationLauncher&) = delete;

    // rule of five
    ApplicationLauncher(ApplicationLauncher&&) = delete;
    ApplicationLauncher& operator=(ApplicationLauncher&&) = delete;

    /// @brief Start request for an application. See also description of IAppInstanceLauncher.
    /// @param[in] &appInstId   ID of application instance
    /// @param[in] notificator      Notification handler
    /// @return StdReturnType
    StdReturnType StartAppInst(const AppInstId& appInstId, IAppInstanceLauncherNotificator* const notificator) override;

    /// @brief Start a request for verification of unexpected termination outside a state transition.
    /// @param[in] &appInstId       ID of application instance
    /// @param[in] notificator      Notification handler
    /// @return StdReturnType
    /// @retval OK for success
    StdReturnType
    StartCheckingForUnexpectedTermination(const AppInstId appInstId, IAppInstanceLauncherNotificator* const notificator) override;

    /// @brief Stop request for an application. See also description of IAppInstanceLauncher.
    /// @param[in] &appInstId   ID of application instance
    /// @param[in] notificator      Notification handler
    /// @return StdReturnType
    StdReturnType StopAppInst(const AppInstId& appInstId, IAppInstanceLauncherNotificator* const notificator) override;

    /// @brief Report application RUNNING. See also description of the IProcess abstract class for more details.
    /// @param[in] appid    Application ID
    void running(const AppInstId appid) override;

    /// @brief Report application TERMINATING. See also description of the IProcess abstract class for more details.
    /// @param[in] appid    Application ID
    void terminating(const AppInstId appid) override;

    /// @brief Report application TERMINATED. See also description of the IProcess abstract class for more details.
    ///
    /// @traceid{SWS_EM_01006}
    /// @uptrace{RS_EM_00103}
    /// @uptrace{RS_EM_00011}
    /// @param[in] appid    Application ID
    /// @param[in] status   Status of termintated application
    /// @param[in] errorinfo    Information on error
    void terminated(const AppInstId appid, const AppTermState status, const siginfo_t* const errorinfo) override;

    /// @brief Report a timeout on an ApplicationInstance Operation.
    /// @param[in] *userData    pointer to user data
    void TimeoutNotification(void* const userData) override;

    /// @brief Return the state of application
    /// @param[in] appid    Application ID
    /// @return uint8_t
    uint8_t GetApplicationState(const AppInstId appid) override;

    /// @brief Check that there are running child processes.
    /// @return true: Child process running or status acquisition failed. false: All child processes are stopped.
    bool isRunChildProc();

private:
    /// @brief Reports the state to the ApplicationInstance by appInstId.
    /// @param[in] appid Application Id for which we report.
    /// @param[in] reportedState State to report.
    /// @param[in] status Status of the termination (if applicable)
    /// @param[in] errorinfo Debug info if the status is failed (if applicable)
    void ReportState(
            const AppInstId appid,
            const ApplicationInstance::State reportedState,
            const AppTermState status,
            const siginfo_t* const errorinfo);

    /// @brief Set checkpoint notification state for SesReporter.
    /// @param[in] *app pointer to Application Instance
    void SetCheckpointNotification(ApplicationInstance* app);

    utils::AppContainer<ApplicationInstance, MAX_SUPPORTED_APP> appContainer; ///< Container of ApplicationInstance objects.
    utils::AppContainer<Operation, MAX_SUPPORTED_APP> opContainer;            ///< Container of Operation objects.

    /// Accessor class to summarize all external interface.
    AplAccessor accessor;
    exm::psn::ProcessStateNotifier proc_notifier;
    exm::ses::SesReporter& m_sesRep;
};
} // namespace apl
} // namespace exm

#endif // APPLICATIONLAUNCHER_HPP_

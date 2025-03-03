//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file        ApplicationLauncher.hpp
/// @brief       interface between APL and PRT
/// @copyright   Robert Bosch GmbH 2018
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

namespace exm
{
namespace apl
{

///  @brief    Main APL class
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
    ApplicationLauncher(IAppInstPropertiesAccessor& propertiesAccessor_, IExecutor& executor_, rep::ICriticalError& criticalError_, rep::IApplicationError& appError_, utils::ITimeoutServer& timeoutServer_);

    /// @brief Destructor
    ~ApplicationLauncher() override;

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
    StdReturnType StartAppInst(
        const AppInstId& appInstId,
        IAppInstanceLauncherNotificator* const notificator) override;

    /// @brief Stop request for an application. See also description of IAppInstanceLauncher.
    /// @param[in] &appInstId   ID of application instance
    /// @param[in] handler      Notification handler
    /// @return StdReturnType
     StdReturnType StopAppInst(
         const AppInstId& appInstId,
         IAppInstanceLauncherNotificator* const handler) override;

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

 private:
     /// @brief Reports the state to the ApplicationInstance by appInstId.
     /// @param[in] appid Application Id for which we report.
     /// @param[in] reportedState State to report.
     /// @param[in] status Status of the termination (if applicable)
     /// @param[in] errorinfo Debug info if the status is failed (if applicable)
     void ReportState(const AppInstId appid, const ApplicationInstance::State reportedState, const AppTermState status, const siginfo_t* const errorinfo);

     /// @brief Reports the changed process state to PHM via shared memory
     /// @param[in] id Application Id for which we report.
     /// @param[in] processStateId State to report.
     /// @param[in] funcGroupId Function group ID
     /// @param[in] funcGroupStateId Function group state ID
     /// @return StdReturnType
     StdReturnType notifyProcessUpdate(int16_t id, exm::apl::ApplicationInstance::State processStateId, int16_t funcGroupId, int16_t funcGroupStateId);

     utils::AppContainer<ApplicationInstance, MAX_SUPPORTED_APP> appContainer; ///< Container of ApplicationInstance objects.
     utils::AppContainer<Operation, MAX_SUPPORTED_APP> opContainer;            ///< Container of Operation objects.

     /// Accessor class to summarize all external interface.
     AplAccessor accessor;
     exm::psn::ProcessStateNotifier proc_notifier;
};
}
}

#endif // APPLICATIONLAUNCHER_HPP_

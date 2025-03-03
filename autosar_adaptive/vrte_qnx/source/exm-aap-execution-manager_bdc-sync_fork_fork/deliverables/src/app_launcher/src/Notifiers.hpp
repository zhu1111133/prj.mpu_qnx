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

/// @file      Notifiers.hpp
/// @brief     Type Definition: Notifiers
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef _NOTIFIERS_HPP_INCLUDED
#define _NOTIFIERS_HPP_INCLUDED

#include "apl/AplAccessor.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "utils/AppInstStatus.hpp"

namespace exm
{
namespace apl
{

/// @brief Stores and calls the cancel and complete notification of an operation made on an ApplicationInstance.
class Notifiers
{
public:
    /// @brief Defaul constructor deleted.
    Notifiers() = delete;

    /// @brief Constructor
    /// @param appInstId Application instance for which we report.
    Notifiers(const AppInstId appInstId);

    /// @brief Constructor
    /// @param appInstId Application instance for which we report.
    /// @param termState Terminate status of the application
    Notifiers(const AppInstId appInstId, const apl::IProcess::AppTermState termState);

    /// @brief Destructor
    ~Notifiers() = default;

    /// @brief prevent copy construction
    Notifiers(const Notifiers& other) = delete;

    /// @brief prevent copy assignment
    Notifiers& operator=(const Notifiers& other) = delete;

    // rule of five
    Notifiers(Notifiers&& other) = delete;
    Notifiers& operator=(Notifiers&& other) = delete;

    /// @brief Calls the notifiers, if needed.
    /// @param accessor       ApplicationLauncher interface accessor
    void Call(AplAccessor& accessor);

    /// @brief Sets the notificator for which needs to be canceled
    /// @param[in] notificator Pointer to a IAppInstanceLauncherNotificator object.
    void SetCancelNotifier(IAppInstanceLauncherNotificator* const notificator);

    /// @brief Sets the notificator for which needs to be canceled
    /// @param[in] notificator Pointer to a IAppInstanceLauncherNotificator object.
    /// @param[in] status Status of the completion.
    void SetCompleteNotifier(IAppInstanceLauncherNotificator* const notificator, const AppInstStatus status);

    /// @brief Gets the time from app spawn till it reports running
    /// @param[in] None
    /// @retval the time in milli seconds
    uint64_t GetOperationCompletionTime();

    /// @brief Sets the time for the app to report running
    /// @param[in] the delta between app start time and app reporting time
    /// @retval none
    void SetOperationCompletionTime(uint64_t timeInMs);

private:
    IAppInstanceLauncherNotificator* cancelNotificator; ///< Notificator for cancellation.
    IAppInstanceLauncherNotificator* finishNotificator; ///< Notificator for completion.
    const AppInstId appId;                              ///< Application instance for which we report.
    AppInstStatus finishStatus;                         ///< Completion state to report.
    uint64_t operationCompletionTime;                   ///< The time from the spawn of an app til it reports running
    apl::IProcess::AppTermState termState;              ///< Terminate status of the application
};

} /* namespace apl */
} /* namespace exm */

#endif

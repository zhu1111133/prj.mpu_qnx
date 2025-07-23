//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef NOTIFICATION_HPP_INCLUDED
#define NOTIFICATION_HPP_INCLUDED

#include <cstdint>
#include <memory>

#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/timers/TimeConversion.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"
#include "xaap/vrte/saf/recovery/supervision/recoveryaction_proxy.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace recovery
{

/* RULECHECKER_comment(0, 14, check_non_private_non_pod_field, "NotificationConfig data is\
 set to public scope", true_no_defect) */
/// @brief Structure containing configuration data for Recovery notification
class NotificationConfig final
{
public:
    /// @brief Name of the RecoveryNotification configuration container
    ara::core::String configName{""};
    /// @brief Instance specifier metamodel path of the PPortPrototype of Phm RecoveryActionInterface
    ara::core::String serviceInstanceSpecifierPath{""};
    /// @brief Function Group Meta Model identifier of the process that is responsible for the monitoring event
    ara::core::String functionGroupMetaModelIdentifier{""};
    /// @brief Maximum acceptable amount of time to wait for an acknowledgment after sending the notification
    timers::NanoSecondType timeout{UINT64_MAX};
};

// Forward declaration
class RecoveryProxyWrapper;

/// @brief Notification class which initiates the recovery action.
/// The recovery action could be a notification to State Management, or directly setting the final timeout state
/// which would eventually trigger a reaction via the watchdog
class Notification
{
public:
    /// @brief Default constructor
    /// @warning If the default constructor is used for the construction of Notification class, the notification
    /// instance will not send the recovery notification to State Management, instead it will directly set the
    /// final timeout state so that the recovery can be handled via watchdog
    Notification();

    /// @brief Parametric constructor
    /// @param [in] f_notificationConfig_r Reference to the configuration structure of Notification class
    /// @note If this parametric constructor is used for the construction of Notification class, the notification
    /// instance will send the recovery notification to State Management
    explicit Notification(const NotificationConfig& f_notificationConfig_r);

    /// @brief Copy constructor for this class is not supported
    Notification(const Notification&) = delete;

    /// @brief Move assignment operator for this class is not supported
    Notification& operator=(Notification&&) & = delete;

    /// @brief Move constructor
    Notification(Notification&&);

    /// @brief Copy assignment operator for this class is not supported
    Notification& operator=(const Notification&) & = delete;

    /// @brief Default destructor
    virtual ~Notification();

    /// @brief Start initialization of proxy instance
    /// @details This invokes StartFindService which will continue to asynchronously look for the proxy instance.
    /// @returns True if StartFindService succeeds, False in case of error
    bool initProxy() noexcept(false);

    /// @brief Send method to trigger sending the notification
    /// This method sends a notification to State Management if this class was constructed with the configuration
    /// data for RecoveryNotification. Otherwise, this method sets the timeout state such that a reaction can then
    /// be triggered via the watchdog
    /// @param [in] f_executionErrorInfo_r Reference to the process error information
    ///                                    (supervision) which should be sent to State
    ///                                    Management
    /// @note The process execution error is used only if this class was constructed with the configuration
    /// data for RecoveryNotification, otherwise it is ignored.
    void send(const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo& f_executionErrorInfo_r);

    /// @brief Send the notifications to State Management (if required), in every cycle of PHM daemon
    /// @note This is done by invoking the Recovery handler of State Management and verifying the feedback
    /// from the Recovery handler methods
    /// @warning The current implementation of VRTE ara::com doesn't support parallel calls to the RecoveryHandler
    /// remote procedure (i.e., if the previous call to the RecoveryHandler is pending, any subsequent calls to
    /// the same remote method will also be in pending state (will be queued)).
    void cyclicTrigger(void);

    /// @brief Method to check if the final timeout state of the recovery notification is reached
    /// @return Boolean flag to indicate if the final timeout has occurred
    ///         (true: Final timeout occurred, false: otherwise)
    bool isFinalTimeoutStateReached(void) const noexcept;

    /// @brief Read the configuration name of the RecoveryNotification configuration container
    /// @details Read the configuration name of the RecoveryNotification
    /// @return A String object   Configuration name of the RecoveryNotification as text string which was read
    const ara::core::String& getConfigName(void) const noexcept;

    /// @brief Returns whether the proxy instance is already available
    /// @return true if a proxy is available, else false
    bool hasProxy() const noexcept;

private:
    /// Alias for proxy type
    using RecoveryProxy = xaap::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy;

    /// @brief Internal states of the Notification
    enum class State : std::uint8_t
    {
        kIdle,               //< Not Sending or waiting for any response
        kTimeout,            //< Final timeout reached
        kSending,            //< Should invoke the RecoveryHandler next
        kWaitingForResponse  //< Waiting for feedback from STM
    };

    /// @brief The current internal state
    State currentState;

    /// @brief Method to invoke the call to the recovery handler method of State Management
    void invokeRecoveryHandler(void);

    /// @brief Method to verify the response from the RecoveryHandler method of State Management
    /// @note This method is responsible to verify if the call to recovery handler of State Management has executed
    /// within the configured timeout
    void verifyRecoveryHandlerResponse(void);

    /// @brief Set the final timeout state for the Recovery notification
    void setFinalTimeoutState(void);

    /// @brief Instance of the structure containing the configuration data pertaining to the Recovery notification
    const NotificationConfig k_notificationConfig{};

    /// @brief Message header used for logging
    const ara::core::String messageHeader;

    /// @brief Instance of the structure containing the process error information (supervision)
    /// which should be sent to State Management
    xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo errorInfo{};

    /// @brief ara::core::Future object containing the future result of the Recovery handler call
    ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>
        recoveryHandlerFutureOutput{};

    /// @brief Start timestamp for evaluation of recovery notification timeout
    timers::NanoSecondType startTimestamp{0U};

    /// @brief Boolean flag to indicate if this class was constructed with the recovery notification configuration
    /// data (true: this class is to be used to trigger notifications to State Management, false: this class is to be
    /// used to directly set the final timeout state such that the recovery is performed via watchdog)
    bool isNotificationConfigAvailable{false};

    /// @brief Wrapper for the proxy handling to separate asynchronous code out of this class
    std::unique_ptr<RecoveryProxyWrapper> proxyWrapper;

    /// @brief Logger
    logging::PhmLogger& logger_r;
};

}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif

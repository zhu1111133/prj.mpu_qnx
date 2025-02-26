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

#include "bosch/vrte/saf/recovery/Notification.hpp"

#include "bosch/vrte/saf/recovery/RecoveryProxyWrapper.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace recovery
{

Notification::Notification() :
    currentState(State::kIdle),
    messageHeader("Notification ( / )"),
    isNotificationConfigAvailable(false),
    proxyWrapper(nullptr),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery))
{
}

Notification::Notification(const NotificationConfig& f_notificationConfig_r) :
    currentState(State::kIdle),
    k_notificationConfig(f_notificationConfig_r),
    messageHeader("Notification (" + k_notificationConfig.configName + ")"),
    isNotificationConfigAvailable(true),
    proxyWrapper(std::make_unique<RecoveryProxyWrapper>()),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery))
{
    // Do the string allocation upfront, so we do not need to allocate memory after initialization
    errorInfo.failedfunctionGroupMetaModelIdentifier.fill(0U);
    for (std::size_t i{0U}; i < k_notificationConfig.functionGroupMetaModelIdentifier.size(); i++)
    {
        errorInfo.failedfunctionGroupMetaModelIdentifier[i] =
            static_cast<std::uint8_t>(k_notificationConfig.functionGroupMetaModelIdentifier[i]);
    }
}

// explicit declaration of destructor needed to make forward declaration work
Notification::~Notification() = default;

/* RULECHECKER_comment(0, 7, check_min_instructions, "Default move constructor is not provided\
a function body", true_no_defect) */
/* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
the member initializer", false) */
/* RULECHECKER_comment(0, 3, check_copy_in_move_constructor, "The default move constructor invokes parameterized\
constructor internally. This invokes ara::core::String copy construction", true_no_defect) */
Notification::Notification(Notification&&) = default;

bool Notification::initProxy() noexcept(false)
{
    if (!isNotificationConfigAvailable)
    {
        // No need to init the proxy, we will never use it
        return true;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    const auto result = proxyWrapper->initProxy(k_notificationConfig.serviceInstanceSpecifierPath);
    if (!result)
    {
        logger_r.LogError() << messageHeader << "StartFindService failed";
    }

    return result;
}

void Notification::send(const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo& f_executionErrorInfo_r)
{
    if (isNotificationConfigAvailable)
    {
        errorInfo.failedProcessExecutionError = f_executionErrorInfo_r.failedProcessExecutionError;
        errorInfo.failedSupervisionType = f_executionErrorInfo_r.failedSupervisionType;

        if (currentState == State::kIdle)
        {
            currentState = State::kSending;
        }
    }
    else
    {
        setFinalTimeoutState();
    }
}

void Notification::cyclicTrigger(void)
{
    if (currentState == State::kSending)
    {
        invokeRecoveryHandler();
    }
    if (currentState == State::kWaitingForResponse)
    {
        verifyRecoveryHandlerResponse();
    }
}

bool Notification::isFinalTimeoutStateReached(void) const noexcept
{
    return (currentState == State::kTimeout);
}

void Notification::invokeRecoveryHandler(void)
{
    if (proxyWrapper->isProxyAvailable())
    {
        recoveryHandlerFutureOutput = proxyWrapper->recoveryHandlerWrapper(errorInfo);
        /// @todo Appropriate action to be taken incase getMonotonicSystemClock returns zero
        startTimestamp = timers::OsClock::getMonotonicSystemClock();

        logger_r.LogInfo() << messageHeader << "RecoveryHandler invoked, timestamp:"
                           << static_cast<int>(timers::TimeConversion::convertNanoSecToMilliSec(startTimestamp))
                           << "[msec]";

        currentState = State::kWaitingForResponse;
    }
    else
    {
        logger_r.LogDebug() << messageHeader << "could not invoke RecoveryHandler, service is not available";

        startTimestamp = 0U;
        setFinalTimeoutState();
    }
}

void Notification::verifyRecoveryHandlerResponse(void)
{
    if (!recoveryHandlerFutureOutput.valid())
    {
        logger_r.LogDebug() << messageHeader << "The future result of the RecoveryHandler has invalid state";

        startTimestamp = 0U;
        setFinalTimeoutState();
        return;
    }

    if (!recoveryHandlerFutureOutput.is_ready())
    {
        /// @todo Appropriate action to be taken incase getMonotonicSystemClock returns zero,
        // as lapsed time cannot be judged
        timers::NanoSecondType endTimeStamp{timers::OsClock::getMonotonicSystemClock()};
        timers::NanoSecondType lapsedTime{endTimeStamp - startTimestamp};

        if (lapsedTime > k_notificationConfig.timeout)
        {
            logger_r.LogDebug() << messageHeader << "Timeout occurred for the RecoveryHandler call. End timestamp:"
                                << static_cast<int>(timers::TimeConversion::convertNanoSecToMilliSec(endTimeStamp))
                                << "[msec]";

            startTimestamp = 0U;
            setFinalTimeoutState();
        }
        return;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    const auto result = recoveryHandlerFutureOutput.GetResult();
    if (!result)
    {
        logger_r.LogDebug() << messageHeader << "RecoveryHandler returned with error:" << result.Error().Message();
    }

    if (!result || !(result->isSuccess))
    {
        logger_r.LogDebug() << messageHeader << "Incorrect response received from the RecoveryHandler call";

        startTimestamp = 0U;
        setFinalTimeoutState();
        return;
    }

    logger_r.LogDebug() << messageHeader << "Correct response received from the RecoveryHandler call";
    startTimestamp = 0U;
    currentState = State::kIdle;
}

void Notification::setFinalTimeoutState(void)
{
    logger_r.LogWarn() << messageHeader << "Final timeout state reached for the RecoveryHandler";

    currentState = State::kTimeout;
}

/* RULECHECKER_comment(1:0,2:0, check_min_instructions, "False positive", false) */
/* RULECHECKER_comment(1:0,1:0, check_member_function_missing_static, "Member function uses non-static members and\
cannot be made static", false) */
const ara::core::String& Notification::getConfigName(void) const noexcept
{
    return k_notificationConfig.configName;
}

bool Notification::hasProxy() const noexcept
{
    if (proxyWrapper)
    {
        return proxyWrapper->isProxyAvailable();
    }
    return false;
}

}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

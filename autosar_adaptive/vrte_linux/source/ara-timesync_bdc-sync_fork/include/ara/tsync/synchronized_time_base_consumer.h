// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
/// @copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file synchronized_time_base_consumer.h
/// @brief Synchronized Time Base Consumer class
//==============================================================================

#ifndef ARA_TSYNC_SYNCHRONIZED_TIMEBASE_CONSUMER_H_
#define ARA_TSYNC_SYNCHRONIZED_TIMEBASE_CONSUMER_H_

#include <chrono>
#include <memory>
#include <mutex>
#include <thread>

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/tsync/consumer_time_base_validation_notification.h"
#include "ara/tsync/synchronized_time_base_status.h"
#include "ara/tsync/time_precision_measurement_type.h"
namespace ara {
namespace tsync {

// forward declarations
class ITimeBaseReader;

/**
 * @brief Class SynchronizedTimeBaseConsumer is the access to the synchronized timebase referenced by the
 * IntstanceSpecifier.
 *
 * It allows to get the current time_point, the rate deviation, the current status and the received user data
 * @traceid{SWS_TS_01000}@tracestatus{valid}
 */
class SynchronizedTimeBaseConsumer final {
   public:
    /**
     * @brief SynchronizedTimeBaseConsumer constructor
     * @param specifier InstanceSpecifier to an PortPrototype of an TimeSynchronizationInterface
     *
     * @traceid{SWS_TS_01001}
     */
    explicit SynchronizedTimeBaseConsumer(const ara::core::InstanceSpecifier& specifier) noexcept;

    /**
     * @brief SynchronizedTimeBaseConsumer destructor
     *
     * @traceid{SWS_TS_01002}
     */
    ~SynchronizedTimeBaseConsumer() noexcept;

    /**
     * @brief Move constructor for SynchronizedTimeBaseConsumer.
     *
     * @traceid{SWS_TS_01003}
     * @threadsafety{re-entrant}
     * @param[in] stbc The SynchronizedTimeBaseConsumer object to be moved.
     */
    SynchronizedTimeBaseConsumer(SynchronizedTimeBaseConsumer&& stbc) noexcept;

    /**
     * @brief Move assignment operator for SynchronizedTimeBaseConsumer.
     *
     * @traceid{SWS_TS_01004}
     * @threadsafety{re-entrant}
     * @param[in] stbc The SynchronizedTimeBaseConsumer object to be moved.
     * @returns The moved SynchronizedTimeBaseConsumer object.
     */
    SynchronizedTimeBaseConsumer& operator=(SynchronizedTimeBaseConsumer&& stbc) & noexcept;

    /**
     * @brief The copy constructor for SynchronizedTimeBaseConsumer shall not be used.
     *
     * @traceid{SWS_TS_01005}
     */
    SynchronizedTimeBaseConsumer(const SynchronizedTimeBaseConsumer&) = delete;

    /**
     * @brief The copy assignment operator for SynchronizedTimeBaseConsumer shall not be used.
     *
     * @traceid{SWS_TS_01006}
     */
    SynchronizedTimeBaseConsumer& operator=(const SynchronizedTimeBaseConsumer&) = delete;

    /**
     * @brief Method to obtain the current time (regardless of the current sync status).
     * @returns The current time of the synchronized clock.
     * @traceid{SWS_TS_01007}
     */
    Timestamp GetCurrentTime() const noexcept;

    /**
     * @brief Method to obtain the current rate deviation of the clock.
     * @returns The current rate deviation.
     * @traceid{SWS_TS_01008}@tracestatus{valid}
     */
    double GetRateDeviation() const noexcept;

    /**
     * @brief Method to obtain a snapshot of the current state of the clock.
     *
     * This includes status flags, clock configuration and the actual time value of the created status object.
     * @returns A clock specific TimeBaseStatus that contains all the relevant clock information.
     * @traceid{SWS_TS_01009}
     */
    SynchronizedTimeBaseStatus GetTimeWithStatus() const noexcept;

    /**
     * @brief Register a notifier function which is called if a StatusFlag is changed (i.e. synchronization state, time
     * leap or userdata).
     *
     * A maximum of one notifier can be registered. Every further registration overwrites the current registration.
     * @traceid{SWS_TS_01010}@tracestatus{valid}
     */
    void RegisterStatusChangeNotifier(std::function<void(const SynchronizedTimeBaseStatus&)> notifier) noexcept;

    /**
     * @brief Unregister a notifier function which is called if a StatusFlag is changed (i.e. synchronization state,
     * time leap or userdata).
     * @traceid{SWS_TS_01011}
     */
    void UnregisterStatusChangeNotifier() noexcept;

    /**
     * @brief Register a notifier function which is called if a synchronization state is changed.
     * @param[in] notifier  The function to unregister.
     *
     * A maximum of one notifier can be registered. Every further registration overwrites the current registration.
     * @traceid{SWS_TS_01012}@tracestatus{valid}
     */
    void RegisterSynchronizationStateChangeNotifier(
        std::function<void(const SynchronizationStatus&)> notifier) noexcept;

    /**
     * @brief Unregister a notifier function which is called if a synchronization state is changed.
     * @traceid{SWS_TS_01013}
     */
    void UnregisterSynchronizationStateChangeNotifier() noexcept;

    /**
     * @brief Register a notifier function which is called if a time leap happend.
     *
     * A maximum of one notifier can be registered. Every further registration overwrites the current registration.
     * @param[in] notifier  The function to be called if the TimeBaseStatus has changed.
     * @traceid{SWS_TS_01014}@tracestatus{valid}
     */
    void RegisterTimeLeapNotifier(std::function<void(const SynchronizedTimeBaseStatus&)> notifier) noexcept;

    /**
     * @brief Unregister a notifier function which is called if a time leap happend.
     * @traceid{SWS_TS_01015}
     */
    void UnregisterTimeLeapNotifier() noexcept;

    /**
     * @brief Method that can be used by time consumer applications to receive time sync parameters.
     *
     * A maximum of one notifier can be registered. Every further registration overwrites the current registration.
     * @param[in] timeBaseProviderNotification time consumer application notification object that will be notified about
     * the availability of a new data block recorded for the Time Base
     * @traceid{SWS_TS_01016}
     */
    void RegisterTimeValidationNotification(
        ConsumerTimeBaseValidationNotification& timeBaseValidationNotification) noexcept;

    /**
     * @brief Method that can be used by time consumer applications to receive time sync parameters.
     * @traceid{SWS_TS_01017}
     */
    void UnregisterTimeValidationNotification() noexcept;

    /**
     * @brief Register a notifier function which is called if a new time precision snapshot is available.
     *
     * A maximum of one notifier can be registered. Every further registration overwrites the current registration.
     * The Tsync will not do any queuing. If needed it has to be done within the notifier.
     * @param[in] notifier  The function to be called.
     * @traceid{SWS_TS_01018}@tracestatus{valid}
     */
    void RegisterTimePrecisionMeasurementNotifier(
        std::function<void(const TimePrecisionMeasurement&)> notifier) noexcept;

    /**
     * @brief Unregister a notifier function which is called if a new time precision snapshot is available.
     * @traceid{SWS_TS_01019}
     */
    void UnregisterTimePrecisionMeasurementNotifier() noexcept;

   private:
    std::unique_ptr<ITimeBaseReader> time_base_reader_;
    mutable void* time_base_handle_ = nullptr;
};

} /* namespace tsync */
} /* namespace ara */

#endif  // ARA_TSYNC_SYNCHRONIZED_TIMEBASE_CONSUMER_H_

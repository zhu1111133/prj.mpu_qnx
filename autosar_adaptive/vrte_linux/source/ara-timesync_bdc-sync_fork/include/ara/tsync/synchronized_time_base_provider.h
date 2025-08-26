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
/// @file synchronized_time_base_provider.h
/// @brief Synchronized Time Base Provider class
//==============================================================================

#ifndef ARA_TSYNC_SYNCHRONIZED_TIMEBASE_PROVIDER_H_
#define ARA_TSYNC_SYNCHRONIZED_TIMEBASE_PROVIDER_H_

#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>

#include "ara/core/future.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/promise.h"
#include "ara/core/span.h"
#include "ara/core/utility.h"
#include "ara/tsync/provider_time_base_validation_notification.h"

namespace ara {
namespace tsync {

// forward declaration
class ITimeBaseWriter;
class ITimeBaseReader;

/**
 * @brief Class SynchronizedTimeBaseProvider is the access to the synchronized timebase referenced by the
 * IntstanceSpecifier.
 *
 * It allows to get the current time_point, the rate deviation, the current status and the received user data
 * @traceid{SWS_TS_01100}
 */
class SynchronizedTimeBaseProvider final {
   public:
    /**
     * @brief SynchronizedTimeBaseProvider constructor
     * @param specifier InstanceSpecifier to a PortPrototype of a TimeSynchronizationInterface
     *
     * @traceid{SWS_TS_01101}
     */
    explicit SynchronizedTimeBaseProvider(const ara::core::InstanceSpecifier &specifier) noexcept;

    /**
     * @brief Move constructor for SynchronizedTimeBaseProvider.
     *
     * @traceid{SWS_TS_01102}
     * @threadsafety{re-entrant}
     * @param[in] stbc The SynchronizedTimeBaseProvider object to be moved.
     */
    SynchronizedTimeBaseProvider(SynchronizedTimeBaseProvider &&stbc) noexcept;

    /**
     * @brief Move assignment operator for SynchronizedTimeBaseProvider.
     *
     * @traceid{SWS_TS_01103}
     * @threadsafety{re-entrant}
     * @param[in] stbc The SynchronizedTimeBaseProvider object to be moved.
     * @returns The moved SynchronizedTimeBaseProvider object.
     */
    SynchronizedTimeBaseProvider &operator=(SynchronizedTimeBaseProvider &&stbc) &noexcept;

    /**
     * @brief The copy constructor for SynchronizedTimeBaseProvider shall not be used.
     *
     * @traceid{SWS_TS_01104}
     */
    SynchronizedTimeBaseProvider(const SynchronizedTimeBaseProvider &) = delete;

    /**
     * @brief The copy assignment operator for SynchronizedTimeBaseProvider shall not be used.
     *
     * @traceid{SWS_TS_01105}
     */
    SynchronizedTimeBaseProvider &operator=(const SynchronizedTimeBaseProvider &) = delete;

    /**
     * @brief Destructor for SynchronizedTimeBaseProvider.
     *
     * @traceid{SWS_TS_01106}
     * @threadsafety{no}
     */
    ~SynchronizedTimeBaseProvider() noexcept;

    /**
     * @brief A method that can be used to set a new time value for the clock.
     *
     * Setting a new time also triggers transmission on the bus.
     * @param[in] timePoint The time information to be set.
     * @param[in] userData The user data to be set.
     * @error TsyncErrc::kTimeCannotSet  the action cannot be executed, because the connection to time sync daemon is
     * currently lost
     * @traceid{SWS_TS_01107}
     */
    ara::core::Result<void> SetTime(ara::tsync::Timestamp timePoint,
                                    ara::core::Span<const ara::core::Byte> userData = {}) noexcept;

    /**
     * @brief A method that can be used to set a new time value for the clock.
     *
     * The clock value is only updated locally, transmission on the bus will happen in the next cycle.
     * @param[in] timePoint The time information to be set.
     * @param[in] userData The user data to be set.
     * @error TsyncErrc::kDaemonConnectionLost  the action cannot be executed, because the connection to time sync
     * daemon is currently lost
     * @tparam Duration The duration type of the time point passed as parameter.
     * @traceid{SWS_TS_01108}
     */
    ara::core::Result<void> UpdateTime(ara::tsync::Timestamp,
                                       ara::core::Span<const ara::core::Byte> userData = {}) noexcept;

    /**
     * @brief Method to obtain the current time (regardless of the current sync status).
     * @returns The current time as clock specific time point.
     * @traceid{SWS_TS_01109}
     */
    ara::tsync::Timestamp GetCurrentTime() const noexcept;

    /**
     * \brief This method can be used to set the rate correction that will be applied to time values.
     * \param[in] rateCorrection The rate correction to be applied. 0.5 is two times slower, whilst 2.0 is 2 times
     * faster.
     * @error ara::tsync::TsyncErrorDomain::Errc::kLimitsExceeded
     * @traceid{SWS_TS_01110}
     */
    ara::core::Result<void> SetRateCorrection(double rateCorrection) noexcept;

    /**
     * @brief Method to obtain the current rate deviation of the clock.
     * @returns The current rate deviation.
     * @traceid{SWS_TS_01111}
     * @uptrace{RS_TS_00018}
     */
    double GetRateDeviation() const noexcept;

    /**
     * @brief Method that can be used to set user data.
     * @param[in] userData The user data to be set.
     * @traceid{SWS_TS_01112}
     */
    ara::core::Result<void> SetUserData(ara::core::Span<const ara::core::Byte> userData) noexcept;

    /**
     * @brief A method to return the user defined data of the time base.
     * @returns A vector of bytes holding the user data that was set during the creation of the status.
     * @traceid{SWS_TS_01113}
     */
    ara::core::Span<const ara::core::Byte> GetUserData() const noexcept;

    /**
     * @brief Method that can be used by time provider applications to receive time sync parameters.
     *
     * A maximum of one notifier can be registered. Every further registration overwrites the current registration.
     * @param[in] timeBaseProviderNotification time provider application notification object that will be notified about
     * the availability of a new data block recorded for the Time Base
     * @traceid{SWS_TS_01114}
     */
    void RegisterTimeValidationNotification(
        ProviderTimeBaseValidationNotification &timeBaseValidationNotification) noexcept;

    /**
     * @brief Method that can be used by time provider applications to receive time sync parameters.
     *
     * @traceid{SWS_TS_01115}
     */
    void UnregisterTimeValidationNotification() noexcept;

   private:
    void UpdateConsumers(void) noexcept;

   private:
    std::unique_ptr<ITimeBaseWriter> time_base_writer_;
    std::unique_ptr<ITimeBaseReader> time_base_reader_;
    mutable void *time_base_handle_ = nullptr;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SYNCHRONIZED_TIMEBASE_PROVIDER_H_

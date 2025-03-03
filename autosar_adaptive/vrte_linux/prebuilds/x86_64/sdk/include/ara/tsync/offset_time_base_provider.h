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
/// @file offset_time_base_provider.h
/// @brief Interface to ara::tsync::OffsetTimeBaseProvider
///
/// @attention Disclaimer - This is currently under development, therefore
/// it should not be used by clients
//==============================================================================

#ifndef ARA_TSYNC_OFFSET_TIMEBASE_PROVIDER_H_
#define ARA_TSYNC_OFFSET_TIMEBASE_PROVIDER_H_

#include <chrono>
#include <cstdint>

#include "ara/core/instance_specifier.h"
#include "ara/tsync/provider_time_base_validation_notification.h"
#include "ara/tsync/synchronized_time_base_status.h"

namespace ara {
namespace tsync {
/**
 * @brief Class OffsetTimeBaseProvider is the access to the offset timebase referenced by the IntstanceSpecifier.
 *
 * It allows to get the current time_point, the rate deviation, the current status and the received user data
 * @traceid{SWS_TS_01200}
 */
class OffsetTimeBaseProvider final {
   public:
    /**
     * @brief OffsetTimeBaseProvider constructor
     * @param specifier InstanceSpecifier to an PortPrototype of an TimeSynchronizationInterface
     *
     * @traceid{SWS_TS_01201}
     */
    explicit OffsetTimeBaseProvider(const ara::core::InstanceSpecifier &specifier) noexcept;

    /**
     * @brief Move constructor for OffsetTimeBaseProvider.
     *
     * @traceid{SWS_TS_01202}
     * @threadsafety{re-entrant}
     * @param[in] stbc The OffsetTimeBaseProvider object to be moved.
     */
    OffsetTimeBaseProvider(OffsetTimeBaseProvider &&stbc) noexcept;

    /**
     * @brief Move assignment operator for OffsetTimeBaseProvider.
     *
     * @traceid{SWS_TS_01203}
     * @threadsafety{re-entrant}
     * @param[in] stbc The OffsetTimeBaseProvider object to be moved.
     * @returns The moved OffsetTimeBaseProvider object.
     */
    OffsetTimeBaseProvider &operator=(OffsetTimeBaseProvider &&stbc) &noexcept;

    /**
     * @brief The copy constructor for OffsetTimeBaseProvider shall not be used.
     *
     * @traceid{SWS_TS_01204}
     */
    OffsetTimeBaseProvider(const OffsetTimeBaseProvider &) = delete;

    /**
     * @brief The copy assignment operator for OffsetTimeBaseProvider shall not be used.
     *
     * @traceid{SWS_TS_01205}
     */
    OffsetTimeBaseProvider &operator=(const OffsetTimeBaseProvider &) = delete;

    /**
     * @brief Destructor for OffsetTimeBaseProvider.
     *
     * @traceid{SWS_TS_01206}
     * @threadsafety{no}
     */
    ~OffsetTimeBaseProvider() noexcept;

    /**
     * @brief A method that can be used to set a new offset time value for the clock. Setting a new time also triggers.
     * transmission on the bus.
     * @param[in] timePoint The time information to be set.
     * @param[in] userData The user data to be set.
     * @error TsyncErrc::kTimeCannotSet  the action cannot be executed, because the connection to time sync daemon is
     * currently lost
     * @traceid{SWS_TS_01207}
     */
    ara::core::Result<void> SetOffsetTime(ara::tsync::Timestamp timePoint,
                                          ara::core::Span<const ara::core::Byte> userData = {}) noexcept;

    /**
     * @brief Method to obtain the current time (regardless of the current sync status).
     * @returns The current time of the synchronized clock.
     * @traceid{SWS_TS_01208}
     */
    ara::tsync::Timestamp GetCurrentTime() const noexcept;

    /**
     * \brief This method can be used to set the rate correction that will be applied to time values.
     * \param[in] rateCorrection The rate correction to be applied. 0.5 is two times slower, whilst 2.0 is 2 times
     * faster.
     * @error ara::tsync::TsyncErrorDomain::Errc::kLimitsExceeded
     * @traceid{SWS_TS_01209}
     */
    ara::core::Result<void> SetRateCorrection(double rateCorrection) noexcept;

    /**
     * @brief Method to obtain the current rate deviation of the clock.
     * @returns The current rate deviation.
     * @traceid{SWS_TS_01210}
     */
    double GetRateDeviation() const noexcept;

    /**
     * @brief Method that can be used to set user data.
     * @param[in] userData The user data to be set.
     * @traceid{SWS_TS_01211}
     */
    ara::core::Result<void> SetUserData(ara::core::Span<const ara::core::Byte> userData) noexcept;

    /**
     * @brief A method to return the user defined data of the time base.
     * @returns User data transported with the timesync protocol.
     * @traceid{SWS_TS_01212}
     */
    ara::core::Span<const ara::core::Byte> GetUserData() const noexcept;

    /**
     * @brief Method that can be used by time provider applications to receive time sync parameters.
     *
     * A maximum of one notifier can be registered. Every further registration overwrites the current registration.
     * @param[in] timeBaseProviderNotification time provider application notification object that will be notified about
     * the availability of a new data block recorded for the Time Base
     * @traceid{SWS_TS_01213}
     */
    void RegisterTimeValidationNotification(
        ProviderTimeBaseValidationNotification &timeBaseValidationNotification) noexcept;

    /**
     * @brief Method that can be used by time provider applications to receive time sync parameters.
     * @traceid{SWS_TS_01214}
     */
    void UnregisterTimeValidationNotification() noexcept;
};

} /* namespace tsync */
} /* namespace ara */

#endif  // ARA_TSYNC_OFFSET_TIMEBASE_PROVIDER_H_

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
/// @file synchronized_time_base_status.h
/// @brief ara::tsync::SynchronizationStatus enumeration
///
/// @attention Disclaimer - This is currently under development, therefore
/// it should not be used by clients
//==============================================================================

#ifndef ARA_TSYNC_SYNCHRONIZED_TIME_BASE_STATUS_H_
#define ARA_TSYNC_SYNCHRONIZED_TIME_BASE_STATUS_H_

#include <cstdint>

#include "ara/core/span.h"
#include "ara/core/utility.h"
#include "ara/tsync/timestamp.h"

namespace ara {
namespace tsync {

// forward declarations
class TsyncAccessMediator;

/**
 * @brief Enumeration that is used to express the communication state of a time base.
 * @traceid{SWS_TS_01050}@tracestatus{valid}
 */
enum class SynchronizationStatus : std::uint32_t {
    /// @brief The TB is not synchronized until startup (inital state)
    kNotSynchronizedUntilStartup = 0,

    /// @brief The TB was not synchronized within a certain time frame
    kTimeOut = 0x1,

    /// @brief The TB is in sync with the time master
    kSynchronized = 0x2,

    /// @brief The TB is in sync with the gateway
    kSynchToGateway = 0x3,
};

/**
 * @brief Enumeration that is used to express the leap jump of a time base.
 * @traceid{SWS_TS_01051}@tracestatus{valid}
 */
enum class LeapJump : std::uint32_t {
    /// @brief No adjustment back or greater than a certain threshold has been made
    kTimeLeapNone = 0,

    /// @brief An adjustment greater than a certain threshold has been made
    kTimeLeapFuture = 1,

    /// @brief An adjustment back in time greater than a certain threshold has been made
    kTimeLeapPast = 2,
};

/**
 * @brief This class represents a snapshot of a time point including his states.
 * @traceid{SWS_TS_01052}@tracestatus{valid}
 */
class SynchronizedTimeBaseStatus final {
   public:
    /**
     * @brief Method that return the synchronization state the object was created.
     * @returns SynchronizationStatus
     * @traceid{SWS_TS_01053}
     */
    SynchronizationStatus GetSynchronizationStatus() const noexcept;

    /**
     * @brief Method that can be used to determin the direction of a leap jump.
     *
     * Only the jump until the previous object creation is included.
     * @returns LeapJump
     * @traceid{SWS_TS_01054}
     */
    LeapJump GetLeapJump() const noexcept;

    /**
     * @brief A method to obtain the creation time of this object.
     * @returns The point in time at which this object was created. Time point is expressed in context of the clock that
     * created this object.
     * @traceid{SWS_TS_01055}
     */
    ara::tsync::Timestamp GetCreationTime() const noexcept;

    /**
     * @brief A method to return the user defined data of the time base.
     * @returns A vector of bytes holding the user data that was set during the creation of the status.
     * A size of zero indicates that no user data is available.
     * @traceid{SWS_TS_01056}
     */
    ara::core::Span<const ara::core::Byte> GetUserData() const noexcept;

    /**
     * @brief Move constructor of SynchronizedTimeBaseStatus
     *
     * @traceid{SWS_TS_01057}
     */
    SynchronizedTimeBaseStatus(SynchronizedTimeBaseStatus&&) noexcept;
    /**
     * @brief Copy constructor of SynchronizedTimeBaseStatus (needed for return by value)
     *
     * @traceid{SWS_TS_01058}
     */
    SynchronizedTimeBaseStatus(const SynchronizedTimeBaseStatus&) noexcept;
    /**
     * @brief Move assignment operator of SynchronizedTimeBaseStatus
     *
     * @traceid{SWS_TS_01059}
     */
    SynchronizedTimeBaseStatus& operator=(SynchronizedTimeBaseStatus&&) & noexcept;
    /**
     * @brief Copy assignment operator of SynchronizedTimeBaseStatus
     *
     * @traceid{SWS_TS_01060}
     */
    SynchronizedTimeBaseStatus& operator=(const SynchronizedTimeBaseStatus&) noexcept;
    /**
     * @brief Destructor of SynchronizedTimeBaseStatus
     *
     * @traceid{SWS_TS_01062}
     */
    ~SynchronizedTimeBaseStatus() = default;

   private:
    friend class TsyncAccessMediator;
    SynchronizedTimeBaseStatus() noexcept;

    SynchronizationStatus _syncStatus;
    LeapJump _leapJump;
    ara::tsync::Timestamp _creationTime;
    ara::core::Span<const ara::core::Byte> _userData;
};

} /* namespace tsync */
} /* namespace ara */

#endif  // ARA_TSYNC_SYNCHRONIZED_TIME_BASE_STATUS_H_

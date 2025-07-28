//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================
//
/// @file      TypeExistence_BT.cpp
/// @brief     Binary Tests - TypeExistence APIs
//=============================================================================

/// @brief TypeExistence Binary Tests
///
/// @page TypeExistenceBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// .. test_spec:: BT_TypeExistence
///     :id: TS_BT_TYPEEXISTENCE
///     :status: accepted
///     :satisfied_by: BT_TESTFILE_TYPEEXISTENCE
///     :tests: SWS_TS_01051, SWS_TS_01050, SWS_TS_01251, SWS_TS_00417, SWS_TS_14170, SWS_TS_14171, SWS_TS_14172,
///             SWS_TS_14173, SWS_TS_14174, SWS_TS_01400, SWS_TS_01401, SWS_TS_14142, SWS_TS_00419, SWS_TS_00428,
///             SWS_TS_01402, SWS_TS_01403, SWS_TS_01404, SWS_TS_01405, SWS_TS_01406, SWS_TS_01407, SWS_TS_01200,
///             SWS_TS_01408, SWS_TS_00415, SWS_TS_14150, SWS_TS_14151, SWS_TS_14152, SWS_TS_14153, SWS_TS_14154,
///             SWS_TS_14155, SWS_TS_14156, SWS_TS_00416, SWS_TS_14160, SWS_TS_14161, SWS_TS_14162, SWS_TS_14163,
///             SWS_TS_14164, SWS_TS_14165, SWS_TS_14166, SWS_TS_14167, SWS_TS_00414, SWS_TS_14140, SWS_TS_14141,
///             SWS_TS_01260, SWS_TS_01261, SWS_TS_01262, SWS_TS_01263, SWS_TS_01264, SWS_TS_01265,
///             PUB_TSYNC_SYNCHRONIZEDTIMEBASECONSUMER_INTERFACE, PUB_TSYNC_SYNCHRONIZEDTIMEBASEPROVIDER_INTERFACE,
///             PUB_TSYNC_TIMESTAMP_INTERFACE, PUB_TSYNC_TIMEBASESTATUS_INTERFACE, PUB_TSYNC_TIMEBASE_INTERFACE,
///             SC_TSYNC, SB_TSYNC_LIB, SB_TSYNC_DAEMON
///     :tags: test_req_based, test_interface
///
///     **Test Scope:**
///
///         Test the existence of enums, structures, classes and their members as specified by Adaptive Time
///         Synchronization.
///
///     **Test Design:**
///
///         Usage of type-trait check methods from the C++ library, together with GoogleTest Framework.
///
///     **Test Cases:**
///
///         .. doxygengroup:: TypeExistence_BT_Test_Cases
///            :project: tsync
///
/// @endverbatim
/// @}

#include <gtest/gtest.h>
#include <stdint.h>

#include <chrono>
#include <type_traits>

#include "ara/core/instance_specifier.h"
#include "ara/tsync/consumer_time_base_validation_notification.h"
#include "ara/tsync/offset_time_base_provider.h"
#include "ara/tsync/synchronized_time_base_provider.h"
#include "ara/tsync/synchronized_time_base_status.h"
#include "ara/tsync/time_precision_measurement_type.h"
#include "ara/tsync/time_validation_measurement_types.h"
#include "ara/tsync/timestamp.h"
#include "lib/TsyncAccessMediator.h"

using namespace ara::core;
using ara::tsync::LeapJump;
using ara::tsync::PdelayInitiatorMeasurementType;
using ara::tsync::PdelayResponderMeasurementType;
using ara::tsync::SynchronizationStatus;
using ara::tsync::TimePrecisionMeasurement;
using ara::tsync::TimeSlaveMeasurementType;
using ara::tsync::Timestamp;

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Enumeration that is used to express ``LeapJump`` of time base.
///
/// **Tests:** :need:`SWS_TS_01051`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, LeapJump) {
    constexpr bool leapjump = std::is_same<std::underlying_type_t<LeapJump>, std::uint32_t>::value;
    ASSERT_TRUE(leapjump);
    std::initializer_list<LeapJump> all_e = {ara::tsync::LeapJump::kTimeLeapNone, ara::tsync::LeapJump::kTimeLeapFuture,
                                             ara::tsync::LeapJump::kTimeLeapPast};
    for (auto e : all_e) {
        switch (e) {
            case LeapJump::kTimeLeapNone:
                ASSERT_EQ(0, static_cast<int>(LeapJump::kTimeLeapNone));
                break;
            case LeapJump::kTimeLeapFuture:
                ASSERT_EQ(1, static_cast<int>(LeapJump::kTimeLeapFuture));
                break;
            case LeapJump::kTimeLeapPast:
                ASSERT_EQ(2, static_cast<int>(LeapJump::kTimeLeapPast));
                break;
        }
    }
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Enumeration that is used to express the communication state of a time base.
///
/// **Tests:** :need:`SWS_TS_01050`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, SynchronizationStatus) {
    constexpr bool synchronization_status =
        std::is_same<std::underlying_type_t<SynchronizationStatus>, std::uint32_t>::value;
    ASSERT_TRUE(synchronization_status);
    std::initializer_list<SynchronizationStatus> all_e = {
        ara::tsync::SynchronizationStatus::kNotSynchronizedUntilStartup, ara::tsync::SynchronizationStatus::kTimeOut,
        ara::tsync::SynchronizationStatus::kSynchronized, ara::tsync::SynchronizationStatus::kSynchToGateway};
    for (auto e : all_e) {
        switch (e) {
            case SynchronizationStatus::kNotSynchronizedUntilStartup:
                ASSERT_EQ(0, static_cast<int>(SynchronizationStatus::kNotSynchronizedUntilStartup));
                break;
            case SynchronizationStatus::kTimeOut:
                ASSERT_EQ(1, static_cast<int>(SynchronizationStatus::kTimeOut));
                break;
            case SynchronizationStatus::kSynchronized:
                ASSERT_EQ(2, static_cast<int>(SynchronizationStatus::kSynchronized));
                break;
            case SynchronizationStatus::kSynchToGateway:
                ASSERT_EQ(3, static_cast<int>(SynchronizationStatus::kSynchToGateway));
                break;
        }
    }
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Standard Timestamp type as alias exists and its members are defined correctly.
///
/// **Tests:** :need:`SWS_TS_01251`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, Timestamp) {
    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp::clock, ara::tsync::TimeBase>::value));
    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp::duration, std::chrono::nanoseconds>::value));
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Standard TimeBase type as alias exists and its members are defined correctly.
///
/// **Tests:** :need:`SWS_TS_01260`, :need:`SWS_TS_01261`, :need:`SWS_TS_01262`, :need:`SWS_TS_01263`, :need:`SWS_TS_01264`, :need:`SWS_TS_01265`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, TimeBase) {
    ASSERT_TRUE((std::is_same<ara::tsync::TimeBase::rep, std::int64_t>::value));
    ASSERT_TRUE((std::is_same<ara::tsync::TimeBase::period, std::nano>::value));
    ASSERT_TRUE((std::is_same<ara::tsync::TimeBase::duration, std::chrono::duration<std::int64_t, std::nano>>::value));
    ASSERT_TRUE((std::is_same<ara::tsync::TimeBase::time_point, std::chrono::time_point<ara::tsync::TimeBase>>::value));
    ASSERT_FALSE(ara::tsync::TimeBase::is_steady);
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Structure with detailed timing data for the pDelay Responder
///
/// **Tests:** :need:`SWS_TS_00417`, :need:`SWS_TS_14170`, :need:`SWS_TS_14172`, :need:`SWS_TS_14173`, :need:`SWS_TS_14174`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, PdelayResponderMeasurementType) {
    ara::tsync::PdelayResponderMeasurementType prmt;
    ASSERT_TRUE(std::is_final<ara::tsync::PdelayResponderMeasurementType>::value);
    ASSERT_TRUE((std::is_same<decltype(prmt.requestReceiptTimestamp), std::uint64_t>::value));
    ASSERT_TRUE((std::is_same<decltype(prmt.responseOriginTimestamp), std::uint64_t>::value));
    ASSERT_TRUE((std::is_same<decltype(prmt.referenceLocalTimestamp), std::uint64_t>::value));
    ASSERT_TRUE((std::is_same<decltype(prmt.referenceGlobalTimestamp), ara::tsync::Timestamp>::value));
    ASSERT_TRUE((std::is_same<decltype(prmt.sequenceId), std::uint16_t>::value));
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Structure with detailed data for precision measurement of the Time Consumer
///
/// **Tests:** :need:`SWS_TS_01400`, :need:`SWS_TS_01401`, :need:`SWS_TS_01402`, :need:`SWS_TS_01403`, :need:`SWS_TS_01404`, :need:`SWS_TS_01405`, :need:`SWS_TS_01406`, :need:`SWS_TS_01407`, :need:`SWS_TS_01408`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, TimePrecisionMeasurement) {
    ara::tsync::TimePrecisionMeasurement tpm;
    ASSERT_TRUE(std::is_final<ara::tsync::TimePrecisionMeasurement>::value);
    ASSERT_TRUE((std::is_same<decltype(tpm.glbSeconds), std::uint32_t>::value));
    ASSERT_TRUE((std::is_same<decltype(tpm.glbNanoSeconds), std::uint32_t>::value));
    ASSERT_TRUE((std::is_same<decltype(tpm.timeBaseStatus), std::uint8_t>::value));
    ASSERT_TRUE((std::is_same<decltype(tpm.virtualLocalTimeLow), std::uint32_t>::value));
    ASSERT_TRUE((std::is_same<decltype(tpm.rateDeviation), std::int16_t>::value));
    ASSERT_TRUE((std::is_same<decltype(tpm.locSeconds), std::uint32_t>::value));
    ASSERT_TRUE((std::is_same<decltype(tpm.locNanoSeconds), std::uint32_t>::value));
    ASSERT_TRUE((std::is_same<decltype(tpm.pathDelay), std::uint32_t>::value));
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Validate finality of the TimeMasterMeasurementType structure and its member types.
///
/// **Tests:** :need:`SWS_TS_00414`, :need:`SWS_TS_14140`, :need:`SWS_TS_14141`, :need:`SWS_TS_14142`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, TimeMasterMeasurementType) {
    ASSERT_TRUE(std::is_final<ara::tsync::TimeMasterMeasurementType>::value);
    ara::tsync::TimeMasterMeasurementType tmmt;

    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp, decltype(tmmt.preciseOriginTimestamp)>::value));
    ASSERT_TRUE((std::is_same<std::uint64_t, decltype(tmmt.syncEgressTimestamp)>::value));
    ASSERT_TRUE((std::is_same<std::uint16_t, decltype(tmmt.sequenceId)>::value));
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Validate TimeSlaveMeasurementType structure and its members.
///
/// **Tests:** :need:`SWS_TS_00415`, :need:`SWS_TS_14150`, :need:`SWS_TS_14151`, :need:`SWS_TS_14152`, :need:`SWS_TS_14153`, :need:`SWS_TS_14154`, :need:`SWS_TS_14155`, :need:`SWS_TS_14156`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, TimeSlaveMeasurementType) {
    ara::tsync::TimeSlaveMeasurementType tsmt;
    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp, decltype(tsmt.preciseOriginTimestamp)>::value));
    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp, decltype(tsmt.referenceGlobalTimestamp)>::value));
    ASSERT_TRUE((std::is_same<std::uint64_t, decltype(tsmt.syncIngressTimestamp)>::value));
    ASSERT_TRUE((std::is_same<std::int64_t, decltype(tsmt.correctionField)>::value));
    ASSERT_TRUE((std::is_same<std::uint64_t, decltype(tsmt.referenceLocalTimestamp)>::value));
    ASSERT_TRUE((std::is_same<std::uint32_t, decltype(tsmt.pDelay)>::value));
    ASSERT_TRUE((std::is_same<std::uint16_t, decltype(tsmt.sequenceId)>::value));
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Validate pDelay Initiator structure type and its members.**
///
/// **Tests:** :need:`SWS_TS_00416`, :need:`SWS_TS_14160`, :need:`SWS_TS_14161`, :need:`SWS_TS_14162`, :need:`SWS_TS_14163`, :need:`SWS_TS_14164`, :need:`SWS_TS_14165`, :need:`SWS_TS_14166`, :need:`SWS_TS_14167`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, PdelayInitiatorMeasurementType) {
    ara::tsync::PdelayInitiatorMeasurementType pdimt;
    ASSERT_TRUE((std::is_same<std::uint64_t, decltype(pdimt.requestOriginTimestamp)>::value));
    ASSERT_TRUE((std::is_same<std::uint64_t, decltype(pdimt.responseReceiptTimestamp)>::value));
    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp, decltype(pdimt.requestReceiptTimestamp)>::value));
    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp, decltype(pdimt.responseOriginTimestamp)>::value));
    ASSERT_TRUE((std::is_same<std::uint64_t, decltype(pdimt.referenceLocalTimestamp)>::value));
    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp, decltype(pdimt.referenceGlobalTimestamp)>::value));
    ASSERT_TRUE((std::is_same<std::uint32_t, decltype(pdimt.pDelay)>::value));
    ASSERT_TRUE((std::is_same<std::uint16_t, decltype(pdimt.sequenceId)>::value));
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify that ProviderTimeBaseValidationNotification is a abstract class.
///
/// **Tests:** :need:`SWS_TS_00419`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, ProviderTimeBaseValidationNotification) {
    ASSERT_TRUE(std::is_abstract<ara::tsync::ProviderTimeBaseValidationNotification>::value);
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify that ConsumerTimeBaseValidationNotification is an abstract class.
///
/// **Tests:** :need:`SWS_TS_00428`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, ConsumerTimeBaseValidationNotification) {
    ASSERT_TRUE(std::is_abstract<ara::tsync::ConsumerTimeBaseValidationNotification>::value);
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify that OffsetTimeBaseProvider is a final class.
///
/// **Tests:** :need:`SWS_TS_01200`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, OffsetTimeBaseProvider) {
    ASSERT_TRUE(std::is_final<ara::tsync::OffsetTimeBaseProvider>::value);
}

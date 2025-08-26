// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      TypeExistence_BT.cpp
/// @brief     binary tests - TypeExistence API
//=============================================================================

///
/// @defgroup TypeExistence_Tests TypeExistence Binary Tests
/// @verbatim embed:rst:leading-slashes
///
/// .. test_spec:: BT_TypeExistence
///     :id: TS_BT_TypeExistence
///     :status: accepted
///     :satisfied_by: BT_TESTFILE_TYPEEXISTENCE, SCT_TC_TYPEEXISTENCE
///     :tests: SWS_TS_01051, SWS_TS_01050, SWS_TS_01251, SWS_TS_00417, SWS_TS_14170, SWS_TS_14171, SWS_TS_14172,
///             SWS_TS_14173, SWS_TS_14174, SWS_TS_01400, SWS_TS_01401, SWS_TS_14142, SWS_TS_00419, SWS_TS_00428,
///             SWS_TS_01402, SWS_TS_01403, SWS_TS_01404, SWS_TS_01405, SWS_TS_01406, SWS_TS_01407, SWS_TS_01200,
///             SWS_TS_01408, SWS_TS_00415, SWS_TS_14150, SWS_TS_14151, SWS_TS_14152, SWS_TS_14153, SWS_TS_14154,
///             SWS_TS_14155, SWS_TS_14156, SWS_TS_00416, SWS_TS_14160, SWS_TS_14161, SWS_TS_14162, SWS_TS_14163,
///             SWS_TS_14164, SWS_TS_14165, SWS_TS_14166, SWS_TS_14167, SWS_TS_00414, SWS_TS_14140, SWS_TS_14141,
///             SWS_TS_01260, SWS_TS_01261, SWS_TS_01262, SWS_TS_01263, SWS_TS_01264, SWS_TS_01265, SB_TSYNC_LIB,
///             SB_TSYNC_DAEMON, SC_TSYNC
///
///     **Test Scope**
///      Test the existence of enums, structures, classes and their members as specified by Adaptive Time
///      Synchronization.
///
///     **Test Design**
///      Usage of type-trait check methods from the C++ library, together with GoogleTest Framework.
///
///     .. doxygengroup:: TypeExistence_BT_Test_Cases
///         :project: tsync
/// @endverbatim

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
#include "internal/TsyncAccessMediator.h"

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
/// **Test Case: Enumeration that is used to express `LeapJump` of time base.**
///
/// **Tests:** :ref:`SWS_TS_01051 <SWS_TS_01051.ara::tsync::LeapJump>`
///
/// **Expected Result:**
///   All assertions hold.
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
/// **Test Case:  Enumeration that is used to express the communication state of a time base.**
///
/// **Tests:** :ref:`SWS_TS_01050 <SWS_TS_01050.ara::tsync::SynchronizationStatus>`
///
/// **Expected Result:**
///   All assertions hold.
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
/// **Test Case: Standard Timestamp type as alias exists and its members are defined correctly.**
///
/// **Tests:** :ref:`SWS_TS_01251 <SWS_TS_01251.ara::tsync::Timestamp>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, Timestamp) {
    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp::clock, ara::tsync::TimeBase>::value));
    ASSERT_TRUE((std::is_same<ara::tsync::Timestamp::duration, std::chrono::nanoseconds>::value));
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Standard TimeBase type as alias exists and its members are defined correctly.**
///
/// **Tests:** :ref:`SWS_TS_01260 <SWS_TS_01260.ara::tsync::TimeBase>`
///            :ref:`SWS_TS_01261 <SWS_TS_01261.ara::tsync::TimeBase::rep>`
///            :ref:`SWS_TS_01262 <SWS_TS_01262.ara::tsync::TimeBase::period>`
///            :ref:`SWS_TS_01263 <SWS_TS_01263.ara::tsync::TimeBase::duration>`
///            :ref:`SWS_TS_01264 <SWS_TS_01264.ara::tsync::TimeBase::time_point>`
///            :ref:`SWS_TS_01265 <SWS_TS_01265.ara::tsync::TimeBase::is_steady>`
///
/// **Expected Result:**
///   All assertions hold.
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
/// **Test Case: Structure with detailed timing data for the pDelay Responder**
///
/// **Tests:** :ref:`SWS_TS_00417 <SWS_TS_00417.ara::tsync::PdelayResponderMeasurementType>`
///            :ref:`SWS_TS_14170 <SWS_TS_14170.ara::tsync::PdelayResponderMeasurementType::requestReceiptTimestamp>`
///            :ref:`SWS_TS_14171 <SWS_TS_14171.ara::tsync::PdelayResponderMeasurementType::responseOriginTimestamp>`
///            :ref:`SWS_TS_14172 <SWS_TS_14172.ara::tsync::PdelayResponderMeasurementType::referenceLocalTimestamp>`
///            :ref:`SWS_TS_14173 <SWS_TS_14173.ara::tsync::PdelayResponderMeasurementType::referenceGlobalTimestamp>`
///            :ref:`SWS_TS_14174 <SWS_TS_14174.ara::tsync::PdelayResponderMeasurementType::sequenceId>`
///
/// **Expected Result:**
///   All assertions hold.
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
/// **Test Case: Structure with detailed data for precision measurement of the Time Slave**
///
/// **Tests:** :ref:`SWS_TS_01400 <SWS_TS_01400.ara::tsync::TimePrecisionMeasurement>`
///            :ref:`SWS_TS_01401 <SWS_TS_01401.ara::tsync::TimePrecisionMeasurement::glbSeconds>`
///            :ref:`SWS_TS_01402 <SWS_TS_01402.ara::tsync::TimePrecisionMeasurement::glbNanoSeconds>`
///            :ref:`SWS_TS_01403 <SWS_TS_01403.ara::tsync::TimePrecisionMeasurement::timeBaseStatus>`
///            :ref:`SWS_TS_01404 <SWS_TS_01404.ara::tsync::TimePrecisionMeasurement::virtualLocalTimeLow>`
///            :ref:`SWS_TS_01405 <SWS_TS_01405.ara::tsync::TimePrecisionMeasurement::rateDeviation>`
///            :ref:`SWS_TS_01406 <SWS_TS_01406.ara::tsync::TimePrecisionMeasurement::locSeconds>`
///            :ref:`SWS_TS_01407 <SWS_TS_01407.ara::tsync::TimePrecisionMeasurement::locNanoSeconds>`
///            :ref:`SWS_TS_01408 <SWS_TS_01408.ara::tsync::TimePrecisionMeasurement::pathDelay>`
///
/// **Expected Result:**
///   All assertions hold.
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
/// **Test Case: Validate finality of the TimeMasterMeasurementType structure and its member types.**
///
/// **Tests:** :ref:`SWS_TS_00414 <SWS_TS_00415.ara::tsync::TimeMasterMeasurementType>`
///            :ref:`SWS_TS_14140 <SWS_TS_14140.ara::tsync::TimeMasterMeasurementType::preciseOriginTimestamp>`
///            :ref:`SWS_TS_14141 <SWS_TS_14141.ara::tsync::TimeMasterMeasurementType::syncEgressTimestamp>`
///            :ref:`SWS_TS_14142 <SWS_TS_14142.ara::tsync::TimeMasterMeasurementType::sequenceId>`
///
/// **Expected Result:**
///   All assertions hold.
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
/// **Test Case: Validate TimeSlaveMeasurementType structure and its members.**
///
/// **Tests:** :ref:`SWS_TS_00415 <SWS_TS_00415.ara::tsync::TimeSlaveMeasurementType>`
///            :ref:`SWS_TS_14150 <SWS_TS_14150.ara::tsync::TimeSlaveMeasurementType::preciseOriginTimestamp>`
///            :ref:`SWS_TS_14151 <SWS_TS_14151.ara::tsync::TimeSlaveMeasurementType::referenceGlobalTimestamp>`
///            :ref:`SWS_TS_14152 <SWS_TS_14152.ara::tsync::TimeSlaveMeasurementType::syncIngressTimestamp>`
///            :ref:`SWS_TS_14153 <SWS_TS_14153.ara::tsync::TimeSlaveMeasurementType::correctionField>`
///            :ref:`SWS_TS_14154 <SWS_TS_14154.ara::tsync::TimeSlaveMeasurementType::referenceLocalTimestamp>`
///            :ref:`SWS_TS_14155 <SWS_TS_14155.ara::tsync::TimeSlaveMeasurementType::pDelay>`
///            :ref:`SWS_TS_14156 <SWS_TS_14156.ara::tsync::TimeSlaveMeasurementType::sequenceId>`
///
/// **Expected Result:**
///   All assertions hold.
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
/// **Tests:** :ref:`SWS_TS_00416 <SWS_TS_00416.ara::tsync::PdelayInitiatorMeasurementType>`
///            :ref:`SWS_TS_14160 <SWS_TS_14160.ara::tsync::PdelayInitiatorMeasurementType::requestOriginTimestamp>`
///            :ref:`SWS_TS_14161 <SWS_TS_14161.ara::tsync::PdelayInitiatorMeasurementType::responseReceiptTimestamp>`
///            :ref:`SWS_TS_14162 <SWS_TS_14162.ara::tsync::PdelayInitiatorMeasurementType::requestReceiptTimestamp>`
///            :ref:`SWS_TS_14163 <SWS_TS_14163.ara::tsync::PdelayInitiatorMeasurementType::responseOriginTimestamp>`
///            :ref:`SWS_TS_14164 <SWS_TS_14164.ara::tsync::PdelayInitiatorMeasurementType::referenceLocalTimestamp>`
///            :ref:`SWS_TS_14165 <SWS_TS_14165.ara::tsync::PdelayInitiatorMeasurementType::referenceGlobalTimestamp>`
///            :ref:`SWS_TS_14166 <SWS_TS_14166.ara::tsync::PdelayInitiatorMeasurementType::pDelay>`
///            :ref:`SWS_TS_14167 <SWS_TS_14167.ara::tsync::PdelayInitiatorMeasurementType::sequenceId>`
///
/// **Expected Result:**
///   All assertions hold.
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
/// **Test Case: Verify that ProviderTimeBaseValidationNotification is a abstract class.**
///
/// **Tests:** :ref:`SWS_TS_00419 <SWS_TS_00419.ara::tsync::ProviderTimeBaseValidationNotification>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, ProviderTimeBaseValidationNotification) {
    ASSERT_TRUE(std::is_abstract<ara::tsync::ProviderTimeBaseValidationNotification>::value);
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that ConsumerTimeBaseValidationNotification is a abstract class.**
///
/// **Tests:** :ref:`SWS_TS_00428 <SWS_TS_00428.ara::tsync::ConsumerTimeBaseValidationNotification>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, ConsumerTimeBaseValidationNotification) {
    ASSERT_TRUE(std::is_abstract<ara::tsync::ConsumerTimeBaseValidationNotification>::value);
}

/// @addtogroup TypeExistence_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that OffsetTimeBaseProvider is a final class.**
///
/// **Tests:** :ref:`SWS_TS_01200 <SWS_TS_01200.ara::tsync::OffsetTimeBaseProvider>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST(BT_TypeExistence, OffsetTimeBaseProvider) {
    ASSERT_TRUE(std::is_final<ara::tsync::OffsetTimeBaseProvider>::value);
}

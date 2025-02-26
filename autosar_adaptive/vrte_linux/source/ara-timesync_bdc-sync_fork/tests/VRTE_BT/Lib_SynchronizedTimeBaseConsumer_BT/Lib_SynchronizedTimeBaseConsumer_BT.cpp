// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Lib_SynchronizedTimeBaseConsumer_BT.cpp
/// @brief     binary tests - SynchronizedTimeBaseConsumer API
//=============================================================================

///
/// @defgroup Lib_SynchronizedTimeBaseConsumer_Tests Lib_SynchronizedTimeBaseConsumer Binary Tests
/// @verbatim embed:rst:leading-slashes
///
/// .. test_spec:: BT_SynchronizedTimeBaseConsumerFixture
///     :id: TS_BT_Lib_SynchronizedTimeBaseConsumer
///     :status: accepted
///     :satisfied_by: BT_TESTFILE_LIB_SYNCHRONIZEDTIMEBASECONSUMER, SCT_TC_LIB_SYNCHRONIZEDTIMEBASECONSUMER
///     :tests: SWS_TS_01000, SWS_TS_01001, SWS_TS_01002, SWS_TS_01003, SWS_TS_01004, SWS_TS_01005, SWS_TS_01006,
///             SWS_TS_01007, SWS_TS_01056, SWS_TS_00120, SB_TSYNC_LIB, SB_TSYNC_DAEMON, SC_TSYNC
///
///     **Test Scope**
///      The existence and finality of SynchronizedTimeBaseConsumer class, and validation of provided APIs.
///
///     **Test Design**
///      A timebase is created with ara-timesync daemon and consumed with SynchronizedTimeBaseConsumer instance.
///
///     .. doxygengroup:: Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
///         :project: tsync
/// @endverbatim

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <type_traits>

#include "ara/core/instance_specifier.h"
#include "ara/tsync/lib/SynchronizedTimeBaseCommon.h"
#include "ara/tsync/synchronized_time_base_consumer.h"
#include "bosch/vrte/tsync/tsync_ptp_lib.h"
#include "internal/TsyncIdMappingsHandler.h"

using namespace ara::tsync;
using namespace ara::core;

class BT_SynchronizedTimeBaseConsumerFixture : public ::testing::Test {
   public:
    void SetUp() override {
        mappings_handler_.AddMapping(1, "valid_tb");
        mappings_handler_.CommitMappingsToSharedMemory();
    }

    void TearDown() override {
        mappings_handler_.UnlinkSharedMemory();
    }

    TsyncIdMappingsHandler mappings_handler_;
};

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the finality trait of `SynchronizedTimeBaseConsumer` class.**
///
/// **Tests:** :ref:`SWS_TS_01000 <sws_ts_01000.ara::tsync::synchronizedtimebaseconsumer>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, Finality) {
    ASSERT_TRUE(std::is_final<SynchronizedTimeBaseConsumer>::value);
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: An instance of the `SynchronizedTimeBaseConsumer` class is created successfully.**
///
/// **Tests:** :ref:`SWS_TS_01001 <sws_ts_01001.ara::tsync::synchronizedtimebaseconsumer::synchronizedtimebaseconsumer>`
///
/// **Expected Result:**
///   no exceptions are thrown
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, Ctor) {
    try {
        SynchronizedTimeBaseConsumer stbcCtor(InstanceSpecifier("sysclock"));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The created instance of the ``SynchronizedTimeBaseConsumer``class is deleted, and the memory allocated
/// to it has been released without any memory leaks observed by the test framework.**
///
/// **Tests:** :ref:`SWS_TS_01002 <SWS_TS_01002.ara::tsync::SynchronizedTimeBaseConsumer::SynchronizedTimeBaseConsumer>`
///
/// **Expected Result:**
///   no exceptions are thrown
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, Dtor) {
    try {
        SynchronizedTimeBaseConsumer* ptr = new SynchronizedTimeBaseConsumer(InstanceSpecifier("sysclock"));
        delete ptr;
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A ``SynchronizedTimeBaseConsumer`` object is moved successfully from one instance to a new instance,
/// pointed to by *this, by construction.**
///
/// **Tests:** :ref:`SWS_TS_01003 <SWS_TS_01003.ara::tsync::SynchronizedTimeBaseConsumer::SynchronizedTimeBaseConsumer>`
///
/// **Expected Result:**
///   no exceptions are thrown
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, MoveCtor) {
    try {
        SynchronizedTimeBaseConsumer stbc(std::move(SynchronizedTimeBaseConsumer(InstanceSpecifier("sysclock"))));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A `SynchronizedTimeBaseConsumer` object is moved successfully from one instance to a new instance,
/// pointed to by *this, by using the assignment operator.**
///
/// **Tests:** :ref:`SWS_TS_01004 <SWS_TS_01004.ara::tsync::SynchronizedTimeBaseConsumer::operator>`
///
/// **Expected Result:**
///   no exceptions are thrown
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, MoveAssingeable) {
    try {
        SynchronizedTimeBaseConsumer stbc = std::move(SynchronizedTimeBaseConsumer(InstanceSpecifier("sysclock")));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A type-trait test on the class that the copy constructible trait is disabled.**
///
/// **Tests:** :ref:`SWS_TS_01005 <SWS_TS_01005.ara::tsync::SynchronizedTimeBaseConsumer::SynchronizedTimeBaseConsumer>`
///
/// **Expected Result:**
///   Test passes.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, DeletedCopyCtor) {
    ASSERT_FALSE(std::is_copy_constructible<SynchronizedTimeBaseConsumer>::value);
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A type-trait test on the class that the copy assignable trait is disabled**
///
/// **Tests:** :ref:`SWS_TS_01006 <SWS_TS_01006.ara::tsync::SynchronizedTimeBaseConsumer::operator>`
///
/// **Expected Result:**
///   Test passes.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, DeletedCopyAssignmentOperator) {
    ASSERT_FALSE(std::is_copy_assignable<SynchronizedTimeBaseConsumer>::value);
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The GetCurrentTime method returns a non-zero duration for a valid time**
///
/// **Tests:** :ref:`SWS_TS_01007 <SWS_TS_01007.ara::tsync::SynchronizedTimeBaseConsumer::GetCurrentTime>`
///
/// **Expected Result:**
///   Test passes, matching time is being read.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, GetCurrentTime) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("valid_tb"));

    // 2. Open the same timebase via the tsync_ptp_lib
    auto rs = TSync_Open();
    ASSERT_EQ(rs, E_OK);
    auto h = TSync_OpenTimebase(1);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    // 3. Set timebase data using the tsync_ptp_lib
    TSync_VirtualLocalTimeType vlt;
    rs = TSync_GetCurrentVirtualLocalTime(h, &vlt);
    ASSERT_EQ(rs, E_OK);
    TSync_TimeStampType ts1 = {};
    ts1.nanoseconds = 12345;
    ts1.seconds = 42;
    ts1.secondsHi = 0;
    rs = TSync_BusSetGlobalTime(h, &ts1, nullptr, nullptr, &vlt);
    ASSERT_EQ(rs, E_OK);

    // 4. Read the timebase data using the SynchronizedTimeBaseConsumer::GetCurrentTime
    // interface
    auto ts_read = stbc.GetCurrentTime();

    // 5. Make sure the obtained timestamp is "almost" the same as the one we wrote
    auto ts2 = ts1;
    ts2.nanoseconds += 200000000;  // + 200ms
    auto ns1 = SynchronizedTimeBaseCommon::GetNsFromTimeStamp(ts1);
    auto ns2 = SynchronizedTimeBaseCommon::GetNsFromTimeStamp(ts2);
    ASSERT_GE(ts_read.time_since_epoch(), ns1);
    ASSERT_LE(ts_read.time_since_epoch(), ns2);
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The GetTimeWithStatus method returns previously set user data**
///
/// **Tests:** :ref:`SWS_TS_01056 <SWS_TS_01056.ara::tsync::SynchronizedTimeBaseConsumer::GetTimeWithStatus>`
///
/// **Expected Result:**
///   Test passes, user data is read.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_UserData) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("valid_tb"));

    // 2. Open the same timebase via the tsync_ptp_lib
    auto rs = TSync_Open();
    ASSERT_EQ(rs, E_OK);
    auto h = TSync_OpenTimebase(1);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    // 3. Set timebase data using the tsync_ptp_lib
    TSync_VirtualLocalTimeType vlt;
    rs = TSync_GetCurrentVirtualLocalTime(h, &vlt);
    ASSERT_EQ(rs, E_OK);
    TSync_TimeStampType ts1 = {};
    ts1.nanoseconds = 12345;
    ts1.seconds = 42;
    ts1.secondsHi = 0;

    // 4. User data
    TSync_UserDataType ud = {3, 1, 2, 3};

    rs = TSync_BusSetGlobalTime(h, &ts1, &ud, nullptr, &vlt);
    ASSERT_EQ(rs, E_OK);

    // 5. Read the status using SynchronizedTimeBaseConsumer::GetTimeWithStatus
    SynchronizedTimeBaseStatus status = stbc.GetTimeWithStatus();
    ara::core::Span<const ara::core::Byte> user_data = status.GetUserData();
    ASSERT_EQ(user_data.size(), ud.userDataLength);
    ASSERT_EQ(static_cast<unsigned char>(user_data[0]), ud.userByte0);
    ASSERT_EQ(static_cast<unsigned char>(user_data[1]), ud.userByte1);
    ASSERT_EQ(static_cast<unsigned char>(user_data[2]), ud.userByte2);
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The GetTimeWithStatus method returns empty user data**
///
/// **Tests:** :ref:`SWS_TS_00120 <SWS_TS_00120.ara::tsync::SynchronizedTimeBaseConsumer::GetTimeWithStatus>`
///
/// **Expected Result:**
///   Test passes, empty user data is returned from status.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_EmptyUserData) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("valid_tb"));

    // 2. Open the same timebase via the tsync_ptp_lib
    auto rs = TSync_Open();
    ASSERT_EQ(rs, E_OK);
    auto h = TSync_OpenTimebase(1);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    // 3. Set timebase data using the tsync_ptp_lib
    TSync_VirtualLocalTimeType vlt;
    rs = TSync_GetCurrentVirtualLocalTime(h, &vlt);
    ASSERT_EQ(rs, E_OK);
    TSync_TimeStampType ts1 = {};
    ts1.nanoseconds = 12345;
    ts1.seconds = 42;
    ts1.secondsHi = 0;

    // 4. Empty user data
    TSync_UserDataType ud = {0, 0, 0, 0};

    rs = TSync_BusSetGlobalTime(h, &ts1, &ud, nullptr, &vlt);
    ASSERT_EQ(rs, E_OK);

    // 5. Read the status using SynchronizedTimeBaseConsumer::GetTimeWithStatus
    SynchronizedTimeBaseStatus status = stbc.GetTimeWithStatus();
    ara::core::Span<const ara::core::Byte> user_data = status.GetUserData();
    ASSERT_TRUE(user_data.empty());
}

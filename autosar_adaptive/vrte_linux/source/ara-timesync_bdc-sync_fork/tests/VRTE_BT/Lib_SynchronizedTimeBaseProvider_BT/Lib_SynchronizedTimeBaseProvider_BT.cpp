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
/// @file      Lib_SynchronizedTimeBaseProvider_BT.cpp
/// @brief     binary tests - SynchronizedTimeBaseProvider API
//=============================================================================

///
/// @defgroup Lib_SynchronizedTimeBaseProvider_Tests Lib_SynchronizedTimeBaseProvider Binary Tests
/// @verbatim embed:rst:leading-slashes
///
/// .. todo:: at ":tests:"": add arch elements for linkage (not modeled yet)
///
/// .. test_spec:: BT_SynchronizedTimeBaseProviderFixture
///     :id: TS_BT_Lib_SynchronizedTimeBaseProvider
///     :status: accepted
///     :satisfied_by: BT_TESTFILE_LIB_SYNCHRONIZEDTIMEBASEPROVIDER, SCT_TC_LIB_SYNCHRONIZEDTIMEBASEPROVIDER
///     :tests: SWS_TS_01100, SWS_TS_01101, SWS_TS_01102, SWS_TS_01103, SWS_TS_01104, SWS_TS_01105, SWS_TS_01106,
///             SWS_TS_01107, SWS_TS_01108, SWS_TS_01109, SWS_TS_01112, SWS_TS_01113, SB_TSYNC_LIB, SB_TSYNC_DAEMON, SC_TSYNC
///
///     **Test Scope**
///      The existence and finality of SynchronizedTimeBaseProvider class, and validation of provided APIs.
///
///     **Test Design**
///      A timebase is created with ara-timesync daemon and accessed with SynchronizedTimeBaseProvider instance.
///
///     .. doxygengroup:: Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
///         :project: tsync
/// @endverbatim

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <type_traits>

#include "ara/core/instance_specifier.h"
#include "ara/tsync/lib/SynchronizedTimeBaseCommon.h"
#include "ara/tsync/synchronized_time_base_provider.h"
#include "bosch/vrte/tsync/tsync_ptp_lib.h"
#include "internal/TsyncIdMappingsHandler.h"
#include "matcher_operators.h"

using namespace ara::tsync;
using namespace ara::core;

class BT_SynchronizedTimeBaseProviderFixture : public ::testing::Test {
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

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the finality trait of `SynchronizedTimeBaseProvider` class.**
///
/// **Tests:** :ref:`SWS_TS_01100 <sws_ts_01100.ara::tsync::SynchronizedTimeBaseProvider>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, Finality) {
    ASSERT_TRUE(std::is_final<SynchronizedTimeBaseProvider>::value);
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: An instance of the `SynchronizedTimeBaseProvider` class is created successfully.**
///
/// **Tests:** :ref:`SWS_TS_01101 <sws_ts_01101.ara::tsync::SynchronizedTimeBaseProvider::SynchronizedTimeBaseProvider>`
///
/// **Expected Result:**
///   no exceptions are thrown
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, Ctor) {
    try {
        SynchronizedTimeBaseProvider stbp(InstanceSpecifier("sysclock"));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The created instance of the ``SynchronizedTimeBaseProvider``class is deleted, and the memory allocated
/// to it has been released without any memory leaks observed by the test framework.**
///
/// **Tests:** :ref:`SWS_TS_01106 <SWS_TS_01106.ara::tsync::SynchronizedTimeBaseProvider::SynchronizedTimeBaseProvider>`
///
/// **Expected Result:**
///   no exceptions are are thrown
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, Dtor) {
    try {
        SynchronizedTimeBaseProvider *ptr = new SynchronizedTimeBaseProvider(InstanceSpecifier("sysclock"));
        delete ptr;
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A ``SynchronizedTimeBaseProvider`` object is moved successfully from one instance to a new instance,
/// pointed to by *this, by construction.**
///
/// **Tests:** :ref:`SWS_TS_01102 <SWS_TS_01102.ara::tsync::SynchronizedTimeBaseProvider::SynchronizedTimeBaseProvider>`
///
/// **Expected Result:**
///   no exceptions are are thrown
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, MoveCtor) {
    try {
        SynchronizedTimeBaseProvider stbp(
            std::move(SynchronizedTimeBaseProvider(ara::core::InstanceSpecifier("sysclock"))));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A `SynchronizedTimeBaseProvider` object is moved successfully from one instance to a new instance,
/// pointed to by *this, by using the assignment operator.**
///
/// **Tests:** :ref:`SWS_TS_01103 <SWS_TS_01103.ara::tsync::SynchronizedTimeBaseProvider::operator>`
///
/// **Expected Result:**
///   no exceptions are are thrown
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, MoveAssingeable) {
    try {
        SynchronizedTimeBaseProvider stbp = std::move(SynchronizedTimeBaseProvider(InstanceSpecifier("sysclock")));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A type-trait test on the class that the copy constructible trait is disabled.**
///
/// **Tests:** :ref:`SWS_TS_01104 <SWS_TS_01104.ara::tsync::SynchronizedTimeBaseProvider::SynchronizedTimeBaseProvider>`
///
/// **Expected Result:**
///   Test passes.
///
/// @endverbatim

TEST_F(BT_SynchronizedTimeBaseProviderFixture, DeletedCopyCtor) {
    ASSERT_FALSE(std::is_copy_constructible<SynchronizedTimeBaseProvider>::value);
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: A type-trait test on the class that the copy assignable trait is disabled**
///
/// **Tests:** :ref:`SWS_TS_01105 <SWS_TS_01105.ara::tsync::SynchronizedTimeBaseProvider::operator>`
///
/// **Expected Result:**
///   Test passes.
///
/// @endverbatim

TEST_F(BT_SynchronizedTimeBaseProviderFixture, DeletedCopyAssignmentOperator) {
    ASSERT_FALSE(std::is_copy_assignable<SynchronizedTimeBaseProvider>::value);
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The GetCurrentTime method returns a non-zero duration for a valid time**
///
/// **Tests:** :ref:`SWS_TS_01109 <SWS_TS_01109.ara::tsync::SynchronizedTimeBaseProvider::GetCurrentTime>`
///
/// **Expected Result:**
///   Test passes, matching time is being read.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, GetCurrentTime) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    static const char *p_shmem_name = "/valid_tb";
    ara::core::StringView shmem_name(p_shmem_name);
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("valid_tb"));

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

    // 4. Read the timebase data using the SynchronizedTimeBaseProvider::GetCurrentTime
    // interface
    auto ts_read = stbp.GetCurrentTime();

    // 5. Make sure the obtained timestamp is "almost" the same as the one we wrote
    auto ts2 = ts1;
    ts2.nanoseconds += 200000000;  // + 200ms
    auto ns1 = SynchronizedTimeBaseCommon::GetNsFromTimeStamp(ts1);
    auto ns2 = SynchronizedTimeBaseCommon::GetNsFromTimeStamp(ts2);
    ASSERT_GE(ts_read.time_since_epoch(), ns1);
    ASSERT_LE(ts_read.time_since_epoch(), ns2);
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The UpdateTime method updates the timestamp of a given timebase**
///
/// **Tests:** :ref:`SWS_TS_01108 <SWS_TS_01108.ara::tsync::SynchronizedTimeBaseProvider::UpdateTime>`
///
/// **Expected Result:**
///   Test passes, timebase is updated.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, UpdateTime) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    static const char *p_shmem_name = "/valid_tb";
    ara::core::StringView shmem_name(p_shmem_name);
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("valid_tb"));

    // 2. Set timebase data using the SynchronizedTimeBaseProvider::UpdateTime
    // interface
    std::chrono::nanoseconds ts_ns(56789);
    Timestamp ts{ts_ns};
    ara::core::Array<ara::core::Byte, 3> span_data = {ara::core::Byte(1), ara::core::Byte(2), ara::core::Byte(3)};
    ara::core::Span<const ara::core::Byte> byte_span(span_data);

    ara::core::Result<void> res = stbp.UpdateTime(ts, byte_span);
    ASSERT_TRUE(res.HasValue());

    // 3. Read the timebase data using the SynchronizedTimeBaseProvider::GetCurrentTime
    // interface
    auto ts_read = stbp.GetCurrentTime();

    // 4. Make sure the obtained timestamp is "almost" the same as the one we wrote
    std::chrono::nanoseconds ns_diff(200000000);  // 200ms
    ASSERT_GE(ts_read.time_since_epoch(), ts.time_since_epoch());
    ASSERT_LE(ts_read.time_since_epoch(), (ts + ns_diff).time_since_epoch());

    // 5. Read the user data and compare it to what we wrote
    auto ud_read = stbp.GetUserData();
    ASSERT_EQ(byte_span, ud_read);
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The SetTime method updates the timestamp of a given timebase and triggers transmission on the bus**
///
/// **Tests:** :ref:`SWS_TS_01107 <SWS_TS_01107.ara::tsync::SynchronizedTimeBaseProvider::SetTime>`
///
/// **Expected Result:**
///   Test passes, timebase is updated.
///
/// **Test Limitation:**
///   An actual transmission on the bus cannot be verified within the scope of a binary test.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, SetTime) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    static const char *p_shmem_name = "/valid_tb";
    ara::core::StringView shmem_name(p_shmem_name);
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("valid_tb"));

    // 2. Set timebase data using the SynchronizedTimeBaseProvider::SetTime
    // interface
    std::chrono::nanoseconds ts_ns(56789);
    Timestamp ts{ts_ns};
    ara::core::Array<ara::core::Byte, 3> span_data = {ara::core::Byte(1), ara::core::Byte(2), ara::core::Byte(3)};
    ara::core::Span<const ara::core::Byte> byte_span(span_data);

    ara::core::Result<void> res = stbp.SetTime(ts, byte_span);
    ASSERT_TRUE(res.HasValue());

    // 3. Read the timebase data using the SynchronizedTimeBaseProvider::GetCurrentTime
    // interface
    auto ts_read = stbp.GetCurrentTime();

    // 4. Make sure the obtained timestamp is "almost" the same as the one we wrote
    std::chrono::nanoseconds ns_diff(200000000);  // 200ms
    ASSERT_GE(ts_read.time_since_epoch(), ts.time_since_epoch());
    ASSERT_LE(ts_read.time_since_epoch(), (ts + ns_diff).time_since_epoch());

    // 5. Read the user data and compare it to what we wrote
    auto ud_read = stbp.GetUserData();
    ASSERT_EQ(byte_span, ud_read);
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The SetUserData method executes successfully**
///
/// **Tests:** :ref:`SWS_TS_01112 <SWS_TS_01112.ara::tsync::SynchronizedTimeBaseProvider::SetUserData>`
///
/// **Expected Result:**
///   Test passes, Result is returned.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, SetUserData) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    static const char *p_shmem_name = "/valid_tb";
    ara::core::StringView shmem_name(p_shmem_name);
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("valid_tb"));

    // 2. Set the user data
    ara::core::Array<ara::core::Byte, 4> span_data = {ara::core::Byte(3), ara::core::Byte(1), ara::core::Byte(2),
                                                      ara::core::Byte(3)};
    ara::core::Span<const ara::core::Byte, 4> byte_span(span_data);
    auto res = stbp.SetUserData(byte_span);

    // 3. Evaluate result
    ASSERT_TRUE(res.HasValue());
}

/// @addtogroup Lib_SynchronizedTimeBaseProvider_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The GetUserData method executes successfully and returns previously set user data**
///
/// **Tests:** :ref:`SWS_TS_01113 <SWS_TS_01113.ara::tsync::SynchronizedTimeBaseProvider::GetUserData>`
///
/// **Expected Result:**
///   Test passes, correct user data is returned.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseProviderFixture, GetUserData) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    static const char *p_shmem_name = "/valid_tb";
    ara::core::StringView shmem_name(p_shmem_name);
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("valid_tb"));

    // 2. Set the user data
    ara::core::Array<ara::core::Byte, 3> span_data = {ara::core::Byte(1), ara::core::Byte(2), ara::core::Byte(3)};
    ara::core::Span<const ara::core::Byte, 3> byte_span(span_data);
    auto res = stbp.SetUserData(byte_span);

    // 3. Evaluate result
    ASSERT_TRUE(res.HasValue());

    // 4. Read and compare the user data
    auto read_ud = stbp.GetUserData();
    ASSERT_TRUE(std::equal(byte_span.begin(), byte_span.end(), read_ud.begin(), read_ud.end()));
}

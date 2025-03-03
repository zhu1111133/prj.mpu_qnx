//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @brief SynchronizedTimeBaseConsumer Binary Tests
///
/// @page SynchronizedTimeBaseConsumerBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// .. test_spec:: BT_SynchronizedTimeBaseConsumerFixture
///     :id: TS_BT_LIB_SYNCHRONIZEDTIMEBASECONSUMER
///     :status: accepted
///     :satisfied_by: BT_TESTFILE_LIB_SYNCHRONIZEDTIMEBASECONSUMER, SCT_TC_LIB_SYNCHRONIZEDTIMEBASECONSUMER
///     :tests: SWS_TS_01000, SWS_TS_01001, SWS_TS_01002, SWS_TS_01003, SWS_TS_01004, SWS_TS_01005, SWS_TS_01006,
///             SWS_TS_01007, SWS_TS_01056, SWS_TS_00120, SC_TSYNC, SB_TSYNC_LIB, SB_TSYNC_DAEMON,
///             PUB_TSYNC_TIMEBASE_INTERFACE, PUB_TSYNC_TIMESTAMP_INTERFACE, PUB_TSYNC_TIMEBASESTATUS_INTERFACE,
///             PUB_TSYNC_SYNCHRONIZEDTIMEBASECONSUMER_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Scope:**
///
///         The existence and finality of SynchronizedTimeBaseConsumer class, and validation of provided APIs.
///
///     **Test Design:**
///
///         A timebase is created with tsync-daemon and consumed with SynchronizedTimeBaseConsumer instance.
///
///     **Test Cases:**
///
///         .. doxygengroup:: Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
///            :project: tsync
///
/// @endverbatim
/// @}

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <type_traits>

#include "ara/core/instance_specifier.h"
#include "lib/SynchronizedTimeBaseCommon.h"
#include "ara/tsync/synchronized_time_base_consumer.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib.h"
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"

using namespace ara::tsync;
using namespace ara::core;

class BT_SynchronizedTimeBaseConsumerFixture : public ::testing::Test {
   public:
    void SetUp() override {
    }

    void TearDown() override {
    }

};

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Check the finality trait of `SynchronizedTimeBaseConsumer` class.
///
/// **Tests:** :need:`SWS_TS_01000`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, Finality) {
    ASSERT_TRUE(std::is_final<SynchronizedTimeBaseConsumer>::value);
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** An instance of the `SynchronizedTimeBaseConsumer` class is created successfully.
///
/// **Tests:** :need:`SWS_TS_01001`
///
/// **Expected Result:** No exceptions are thrown.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, Ctor) {
    try {
        SynchronizedTimeBaseConsumer stbcCtor(InstanceSpecifier("sysclock_consumer"));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** The created instance of the ``SynchronizedTimeBaseConsumer``class is deleted, and the memory
/// allocated to it has been released without any memory leaks.
///
/// **Tests:** :need:`SWS_TS_01002`
///
/// **Expected Result:** No exceptions are thrown.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, Dtor) {
    try {
        SynchronizedTimeBaseConsumer* ptr = new SynchronizedTimeBaseConsumer(InstanceSpecifier("sysclock_consumer"));
        delete ptr;
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** A ``SynchronizedTimeBaseConsumer`` object is moved successfully from one instance to a new instance
/// pointed to by *this, by construction.**
///
/// **Tests:** :need:`SWS_TS_01003`
///
/// **Expected Result:** No exceptions are thrown.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, MoveCtor) {
    try {
        SynchronizedTimeBaseConsumer stbc(std::move(SynchronizedTimeBaseConsumer(InstanceSpecifier("sysclock_consumer"))));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** A ``SynchronizedTimeBaseConsumer`` object is moved successfully from one instance to a new instance
/// pointed to by *this, by using the assignment operator.**
///
/// **Tests:** :need:`SWS_TS_01004`
///
/// **Expected Result:** No exceptions are thrown.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, MoveAssingeable) {
    try {
        SynchronizedTimeBaseConsumer stbc = std::move(SynchronizedTimeBaseConsumer(InstanceSpecifier("sysclock_consumer")));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** A type-trait test on the class to verify that the copy constructible trait is disabled.
///
/// **Tests:** :need:`SWS_TS_01005`
///
/// **Expected Result:** Type-Trait check passes successfully.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, DeletedCopyCtor) {
    ASSERT_FALSE(std::is_copy_constructible<SynchronizedTimeBaseConsumer>::value);
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** A type-trait test on the class to verify that the copy assignable trait is disabled.
///
/// **Tests:** :need:`SWS_TS_01006`
///
/// **Expected Result:** Type-Trait check passes successfully.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, DeletedCopyAssignmentOperator) {
    ASSERT_FALSE(std::is_copy_assignable<SynchronizedTimeBaseConsumer>::value);
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** The GetTimeWithStatus method returns kNotSynchronizedUntilStartup.
///
/// **Tests:** :need:`SWS_TS_01053`
///
/// **Expected Result:** Test passes, the status returned is ``kNotSynchronizedUntilStartup`` as
/// ``TSync_BusSetGlobalTime()`` was never called.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_NotSynchronized) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("sysclock_consumer"));

    // 2. Open the same timebase via the tsync_ptp_lib
    auto rs = TSync_Open();
    ASSERT_EQ(rs, E_OK);
    auto h = TSync_OpenTimebase(1);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    // 3. Read the status using SynchronizedTimeBaseConsumer::GetTimeWithStatus
    SynchronizedTimeBaseStatus status = stbc.GetTimeWithStatus();
    ASSERT_EQ(SynchronizationStatus::kNotSynchronizedUntilStartup, status.GetSynchronizationStatus());
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** The GetCurrentTime method returns a non-zero duration for a valid time.
///
/// **Tests:** :need:`SWS_TS_01007`
///
/// **Expected Result:** Test passes, matching time is being read.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, GetCurrentTime) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("sysclock_consumer"));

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
/// **Test Case:** The GetTimeWithStatus method returns previously set user data.
///
/// **Tests:** :need:`SWS_TS_01056`
///
/// **Expected Result:** Test passes, user data is read.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_UserData) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("sysclock_consumer"));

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
/// **Test Case:** The GetTimeWithStatus method returns empty user data.
///
/// **Tests:** :need:`SWS_TS_00120`
///
/// **Expected Result:** Test passes, empty user data is returned from status.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_EmptyUserData) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("sysclock_consumer"));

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

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** The ``GetTimeWithStatus`` method returns ``kSynchronized`` status upon synchronization.
///
/// **Tests:** :need:`SWS_TS_01053`
///
/// **Expected Result:** Test passes, the status returned is ``kSynchronized`` after a successful call to
/// ``TSync_BusSetGlobalTime()``.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_Synchronized) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("sysclock_consumer"));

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
    ASSERT_EQ(SynchronizationStatus::kSynchronized, status.GetSynchronizationStatus());
}

/// @addtogroup Lib_SynchronizedTimeBaseConsumer_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** The GetTimeWithStatus method returns ``kTimeOut`` after the elapsed timeout value.
///
/// **Tests:** :need:`SWS_TS_01053`
///
/// **Expected Result:** Test passes, the status returned is ``kTimeout``.
///
/// @endverbatim
TEST_F(BT_SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_Timeout) {
    // 1. Create a valid timebase from the ones prepared by the fixture
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("sysclock_consumer"));

    // 2. Open the same timebase via the tsync_ptp_lib
    auto rs = TSync_Open();
    ASSERT_EQ(rs, E_OK);
    auto h = TSync_OpenTimebase(1);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    // 3. Set timeout for the timebase
    rs = TSync_SetTimeoutStatus(h);
    ASSERT_EQ(rs, E_OK);

    // 4. Read the status using SynchronizedTimeBaseConsumer::GetTimeWithStatus
    SynchronizedTimeBaseStatus status = stbc.GetTimeWithStatus();

    ASSERT_EQ(SynchronizationStatus::kTimeOut, status.GetSynchronizationStatus());
}

//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <ara/core/core_error_domain.h>
#include <ara/core/promise.h>

#include "MockFunctionGroup.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockRecoveryProxyWrapper.hpp"
#include "MockTimeConversion.hpp"
#include "bosch/vrte/saf/recovery/Notification.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using ::testing::_;
using ::testing::An;
using ::testing::AnyNumber;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SetArgReferee;

using namespace ara::phm;
using namespace bosch::vrte::saf;
using namespace bosch::vrte::saf::recovery::supervision;

namespace tests
{
namespace unittests
{
/// @brief Unit Test of Notification class
///
/// @page NotificationUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Notification_UT
///     :id: TS_CLASS_Notification
///     :status: accepted
///     :tests: SC_ARA_PHM_RECOVERY-NOTIFICATION,
///             SC_BOSCH_VRTE_SAF_RECOVERY
///
///     **Test Scope**
///
///         This unit test case is to verify the functionalities of namespace recovery::Notification class
///
///     **Test Design**
///
///         Google test with mocked interfaces for RecoveryActionImpl, RecoveryProxyWrapper
///         and FunctionGroup classes.
///
///     **Test cases**
///
///     .. doxygenpage:: NotificationUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}

using test::LogCheck;

class Notification_UT : public ::testing::Test
{
protected:
    void SetUp()
    {
        ON_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).WillByDefault(Return(true));

        recoveryNotificationCfg.configName = "StmRecoveryNotification";
        recoveryNotificationCfg.serviceInstanceSpecifierPath =
            "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
            "StmAdaptiveApp/PPortActionRedAlert";
        recoveryNotificationCfg.timeout = timeout;

        testSupervisionErrorInfo.failedProcessExecutionError = 0U;
        testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
        testSupervisionErrorInfo.failedSupervisionType = static_cast<uint32_t>(TypeOfSupervision::DeadlineSupervision);
    }
    void TearDown()
    {
        // Do nothing
    }
    ~Notification_UT()
    {
        // Do nothing
    }

    recovery::NotificationConfig recoveryNotificationCfg;
    timers::NanoSecondType timeout{2000 * 1000 * 1000U};  // 2 sec
    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;
    LogCheck logCheck;
};

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of Notification class.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Successful construction of Notification class*                                         |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of Notification class                     |  None                          |
///|         |by providing the Recovery notification configuration          |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the construction of Notification class               |  TRUE(The public APIs of the   |
///|         |is successful by verifying that the public APIs can be        |  class are executed with       |
///|         |executed successfully with the created object.                |  desired outcome when called   |
///|         |                                                              |  using the object of the       |
///|         |                                                              |  Notification class)           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 2: Successful construction of Notification class using default constructor*               |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of Notification class                     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Check if the construction of Notification class               |  TRUE(The public APIs of the   |
///|         |is successful by verifying that the public APIs can be        |  class are executed with       |
///|         |executed successfully with the created object.                |  desired outcome when called   |
///|         |                                                              |  using the object of the       |
///|         |                                                              |  Notification class)           |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, VerifyConstruction)
{
    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).Times(1);
    ASSERT_TRUE(recoveryNotification.initProxy());
    // ****** Test Scenario 1: Construction of Notification object *************
    // Send is actually only required one time, but cyclical call does not hurt
    recoveryNotification.send(testSupervisionErrorInfo);
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), false);
    EXPECT_EQ(recoveryNotification.getConfigName(), recoveryNotificationCfg.configName);

    recovery::Notification recoveryNotificationDfl;
    // ****** Test Scenario 2: Construction of Notification object by default constructor *************
    // Send is actually only required one time, but cyclical call does not hurt
    recoveryNotificationDfl.send(testSupervisionErrorInfo);
    EXPECT_EQ(recoveryNotificationDfl.isFinalTimeoutStateReached(), true);
    EXPECT_EQ(recoveryNotificationDfl.getConfigName(), "");
    EXPECT_FALSE(recoveryNotificationDfl.hasProxy());
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify cyclicTrigger method of Notification class recovery handler errors.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Test Scenario 1: Final timeout state reached for the recovery handler due to exception while accessing  |
///|future object*                                                                                           |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of Notification class                     |  None                          |
///|         |by providing the Recovery notification configuration          |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Mock return value of future object such that exception        |  isFinalTimeoutState is Set    |
///|         |is thrown                                                     |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 2: Final timeout state reached for the recovery handler due to invalid state*             |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of Notification class                     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Mock return value of future object such that Invalid          |  isFinalTimeoutState is Set    |
///|         |state is returned                                             |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|*Test Scenario 3: Final timeout state reached for the recovery handler due to not ready Future           |
///|object*                                                                                                  |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of Notification class                     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Mock return value of future object such that exception        |  isFinalTimeoutState is Set    |
///|         |is thrown                                                     |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, VerifyCyclicTriggerFuture)
{
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).Times(3).WillRepeatedly(Return(true));
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).Times(3).WillRepeatedly(Return(true));

    // ****** Test Scenario 1: Final timeout state reached for the recovery handler due to exception
    // accessing while future object
    ara::core::Promise<recovery::supervision::OutputRecoveryHandlerWrapper> throwRecoveryHandler;
    throwRecoveryHandler.set_exception(std::make_exception_ptr(std::bad_alloc()));
    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    ASSERT_TRUE(recoveryNotification.initProxy());

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, recoveryHandlerWrapper(_)).Times(1).WillOnce([&] {
        return throwRecoveryHandler.get_future();
    });
    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertNanoSecToMilliSec(_)).Times(1).WillOnce(Return(2000.123456));

    recoveryNotification.send(testSupervisionErrorInfo);
    timers::mockReturnValueGetMonotonicSystemClock = 100;

    logCheck.capture();
    recoveryNotification.cyclicTrigger();
    logCheck.expectLog(__LINE__, {LogCheck::DEBUG, "exception", "broken promise"}, true /*permissive*/);

    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);

    // Test Scenario 2: Final timeout state reached for the recovery handler due to invalid state
    // Default constructed Future will have state invalid
    ara::core::Future<recovery::supervision::OutputRecoveryHandlerWrapper> invalidFuture;

    recovery::Notification recoveryNotificationInvalid(recoveryNotificationCfg);
    ASSERT_TRUE(recoveryNotificationInvalid.initProxy());
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, recoveryHandlerWrapper(_)).Times(1).WillOnce([&] {
        return std::move(invalidFuture);
    });

    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertNanoSecToMilliSec(_)).Times(1).WillOnce(Return(3000.123456));

    for (uint8_t i = 0; i <= 1; i++)
    {
        recoveryNotificationInvalid.send(testSupervisionErrorInfo);
        timers::mockReturnValueGetMonotonicSystemClock = 100;
        recoveryNotificationInvalid.cyclicTrigger();
    }

    EXPECT_EQ(recoveryNotificationInvalid.isFinalTimeoutStateReached(), true);

    // Test Scenario 3: Final timeout state reached for the recovery handler due to not ready future object
    // Promise without set_value is valid but not_ready
    ara::core::Promise<recovery::supervision::OutputRecoveryHandlerWrapper> notReadyRecoveryHandler;
    recovery::Notification recoveryNotificationNotReady(recoveryNotificationCfg);
    ASSERT_TRUE(recoveryNotificationNotReady.initProxy());

    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, recoveryHandlerWrapper(_)).Times(1).WillOnce([&] {
        return notReadyRecoveryHandler.get_future();
    });

    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertNanoSecToMilliSec(_))
        .Times(2)
        .WillOnce(Return(4000.123456))
        .WillOnce(Return(4500.123456));

    timers::mockReturnValueGetMonotonicSystemClock = 100;
    timers::mockIncrementOffsetGetMonotonicSystemClock = timeout - 100;
    recoveryNotificationNotReady.send(testSupervisionErrorInfo);
    for (uint8_t i = 0; i <= 1; i++)
    {
        recoveryNotificationNotReady.cyclicTrigger();
        timers::mockIncrementOffsetGetMonotonicSystemClock = timeout + 100;
    }

    EXPECT_EQ(recoveryNotificationNotReady.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Notification times out when no proxy is available when invoking RecoveryHandler.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Final timeout state reached due to empty RecoveryActionProxy container*                                 |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of Notification class                     |  None                          |
///|         |by providing the Recovery notification configuration          |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Trigger Sending of a RecoveryNotification                     |  isFinalTimeoutState is Set    |
///|         |                                                              |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
/// @endverbatim
/// @}
TEST_F(Notification_UT, NotificationTimesOut_WhenNoProxyAvailable)
{
    // Step 1
    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).WillOnce(Return(true));
    ASSERT_TRUE(recoveryNotification.initProxy());

    // Step 2
    recoveryNotification.send(testSupervisionErrorInfo);
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).Times(2).WillRepeatedly(Return(false));
    recoveryNotification.cyclicTrigger();
    ASSERT_FALSE(recoveryNotification.hasProxy());
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Notifcation goes to timeout state when no ACK is received from STM in time.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Successful transmission of Recovery notification. No acknowledgement received from the                  |
///|state management*                                                                                        |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of Notification class                     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Send error information without getting a response             |  isFinalTimeoutState is Set    |
///+---------+--------------------------------------------------------------+--------------------------------+
/// @endverbatim
/// @}
TEST_F(Notification_UT, NotificationTimesOut_WhenNoAckReceived)
{
    ara::core::Promise<recovery::supervision::OutputRecoveryHandlerWrapper> noAckRecoveryHandler;
    noAckRecoveryHandler.set_value(recovery::supervision::OutputRecoveryHandlerWrapper{.isSuccess = false});

    // Step 1
    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).WillOnce(Return(true));
    ASSERT_TRUE(recoveryNotification.initProxy());
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, recoveryHandlerWrapper(_)).Times(1).WillOnce([&] {
        return noAckRecoveryHandler.get_future();
    });
    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertNanoSecToMilliSec(_)).Times(1).WillOnce(Return(1000.123456));

    // Step 2
    recoveryNotification.send(testSupervisionErrorInfo);
    timers::mockReturnValueGetMonotonicSystemClock = 100;
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).Times(2).WillRepeatedly(Return(true));
    recoveryNotification.cyclicTrigger();
    ASSERT_TRUE(recoveryNotification.hasProxy());

    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that timeout state is not reached when ACK is received in time.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Successful transmission of Recovery notification and acknowledgement received from the                  |
///|state management*                                                                                        |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of Notification class                     |  None                          |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Send error information when proxy is available and            | isFinalTimeoutState is not Set |
///|         |returns ACK                                                   |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
/// @endverbatim
/// @}
TEST_F(Notification_UT, NotificationSucceeds_WhenAckReceived)
{
    // Step 1
    ara::core::Promise<recovery::supervision::OutputRecoveryHandlerWrapper> ackRecoveryHandler;
    ackRecoveryHandler.set_value(recovery::supervision::OutputRecoveryHandlerWrapper{.isSuccess = true});
    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).WillOnce(Return(true));
    ASSERT_TRUE(recoveryNotification.initProxy());
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, recoveryHandlerWrapper(_)).Times(1).WillOnce([&] {
        return ackRecoveryHandler.get_future();
    });
    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertNanoSecToMilliSec(_)).Times(1).WillOnce(Return(2000.123456));

    // Step 2
    recoveryNotification.send(testSupervisionErrorInfo);
    timers::mockReturnValueGetMonotonicSystemClock = 100;
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).WillOnce(Return(true));
    recoveryNotification.cyclicTrigger();

    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), false);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that Notification goes to Timeout state when StartFindService call fails**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|*Final timeout state reached due to StartFindService failure*                                            |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      1  |Construct an object of Notification class                     |  None                          |
///|         |by providing the Recovery notification configuration          |                                |
///+---------+--------------------------------------------------------------+--------------------------------+
///|      2  |Send errorInfo when no proxy is available                     |  isFinalTimeoutState is Set    |
///+---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST_F(Notification_UT, NotificationTimesOut_WhenStartFindServiceFails)
{
    // Step 1
    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).WillOnce(Return(false));
    ASSERT_FALSE(recoveryNotification.initProxy());

    // Step 2
    recoveryNotification.send(testSupervisionErrorInfo);
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, isProxyAvailable()).WillOnce(Return(false));
    recoveryNotification.cyclicTrigger();

    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);
}

/// @page NotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that StartFindService is not called in case of a DummyNotification.**
///
///+---------+--------------------------------------------------------------+--------------------------------+
///|Test Step|        Description                                           |    Expected Result             |
///+=========+==============================================================+================================+
///|      1  |Construct an object of Notification class without config      |                                |
///|         |and invoke `initProxy` method                                 | init of RecoveryProxyWrapper   |
///|         |and invoke `initProxy` method                                 | not invoked                    |
///+---------+--------------------------------------------------------------+--------------------------------+
/// @endverbatim
/// @}
TEST_F(Notification_UT, InitProxyIgnored_WhenNotificationConfigAvailable)
{
    // Step 1
    recovery::Notification recoveryNotification;
    EXPECT_CALL(*recovery::s_mockRecoveryProxyWrapper_p, initProxy(_)).Times(0);
    ASSERT_TRUE(recoveryNotification.initProxy());
}

}  // namespace unittests
}  // namespace tests

// main function of test script
int main(int argc, char** argv)
{
    int retval;

    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    retval = RUN_ALL_TESTS();

    delete recovery::s_mockRecoveryProxyWrapper_p;
    delete timers::s_mockTimeConversion_p;

    return retval;
}

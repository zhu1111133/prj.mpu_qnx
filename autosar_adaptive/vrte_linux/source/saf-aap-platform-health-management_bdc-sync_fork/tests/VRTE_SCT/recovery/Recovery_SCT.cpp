//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

// GTest
#include "gmock/gmock.h"
#include "gtest/gtest.h"

// Include header for unit under test
#define private public
#include "bosch/vrte/saf/recovery/Notification.hpp"
#undef private

#include <ara/core/core_error_domain.h>
#include <ara/core/promise.h>

// Mocks
#include "MockFunctionGroup.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockRecoveryActionImpl.hpp"
#include "MockTimeConversion.hpp"
#include "bosch/vrte/saf/recovery/supervision/recoveryaction_proxy.h"
#include "bosch/vrte/saf/recovery/supervision/recoveryaction_skeleton.h"
#include "bosch/vrte/saf/test/LogCheck.hpp"

// Ara-phm
#include "ara/phm/recovery_action.h"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"

using namespace bosch::vrte;
using namespace bosch::vrte::saf;
using namespace bosch::vrte::saf::recovery::supervision;
using namespace ara::phm;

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

using test::LogCheck;

bool s_mockInvalidateFuture;
bool s_mockReturnNotReadyFuture;
bool s_mockThrowExceptionFuture;

namespace tests
{
namespace componenttests
{

/// @brief Recovery Component Test
///
/// @page RecoveryCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Recovery_SCT
///      :id: TS_COMPONENT_RECOVERY
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_RECOVERY
///
///      **Test Scope**
///
///          This component test is focusing on Recovery component .
///          Interaction between the Notification class and RecoveryActionProxy mock
///          is verified as it is shown in sequence diagram(s)
///
///          - :ref:`seq-phm-stm-recovery-notification`.
///
///      **Test Step**
///          1. To execute the test, run the following command:
///             "./Recovery_SCT"
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - Notification class
///
///          For the generated ara::com proxy class, its mock is used to verify if the calls to interfaces of
///          RecoveryAction classes lead to forwarding of the calls to the corresponding interfaces of the generated
///          Proxy class.
///
///      **Test cases**
///
///      .. doxygenpage:: RecoveryCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
/// @brief Test wrapper class for ara::phm::RecoveryAction, to provide a dummy implementation of the
class Recovery_SCT : public ::testing::Test
{
public:
    Recovery_SCT()
    {
    }

    void SetUp()
    {
    }

    void TearDown()
    {
    }

    ~Recovery_SCT()
    {
    }

    LogCheck logCheck;
};

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify normal behaviour in a loop: Final timeout not reached, recovery handler service is available,
///   currentSTate member set to kIdle**
///
/// ========= ================================================================= ========================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ========================================
///   Setup   | Notification Config
///           |     ConfigNameName: "StmRecoveryNotification"
///           |     ServiceInstanceSpecifierPath:
///           |         "StmPublisherExe/RootSwComp_0/
///           |           SwCompPrototype_0/StmAdaptiveApp/PPortActionRedAlert"
///           |     Timeout: 2 seconds
///           | SupervisionErrorInfo
///           |     FailedProcessExecutionError: 0
///           |     FailedfunctionGroupInstanceSpecifier:
///           |                 "/RB/VRTE/Mode_Declaration_Groups/MachineState"
///           |     FailedSupervisionType: DeadlineSupervision
///     1     | Send the SupervisionErrorInfo                                   | SupervisionErrorInfo Available,
///           |                                                                 | currentState member
///           |                                                                 | is set to kSending
///           |                                                                 |
///     2     | Repeatedly call the cyclicTrigger function                      | Final Timeout state is not reached
///           |                                                                 | Recovery handler service is available
///           |                                                                 | currentState member is set to kIdle
/// ========= ================================================================= ========================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, VerifyCyclicTriggerMultipleFinalTimeoutNotReached)
{
    // Construction
    timers::NanoSecondType timeout{2000 * 1000 * 1000U};  // 2 sec
    useconds_t cycleTimeUs{1000 * 100};                   // 0.1 sec

    recovery::NotificationConfig recoveryNotificationCfg;

    recoveryNotificationCfg.configName = "StmRecoveryNotification";
    recoveryNotificationCfg.serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert";
    recoveryNotificationCfg.timeout = timeout;

    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    recovery::supervision::proxy::s_mockEmptyServiceHandleContainer = false;
    ASSERT_TRUE(recoveryNotification.initProxy());

    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;
    testSupervisionErrorInfo.failedProcessExecutionError = 0U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision);

    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertNanoSecToMilliSec(_))
        .Times(AnyNumber())
        .WillRepeatedly(Return(1));

    // Send is actually only required one time, but cyclical call does not hurt
    recoveryNotification.send(testSupervisionErrorInfo);

    // Prove that the recovery notification is trying to send
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kSending);

    struct recovery::supervision::OutputRecoveryHandlerWrapper resultOfRecoveryHandler = {};
    resultOfRecoveryHandler.isSuccess = true;
    ara::core::Promise<recovery::supervision::OutputRecoveryHandlerWrapper> successRecoveryHandler;
    successRecoveryHandler.set_value(resultOfRecoveryHandler);
    EXPECT_CALL(*recovery::supervision::proxy::s_mockRecoveryActionProxy_p, RecoveryHandlerWrapper(_))
        .Times(1)
        .WillRepeatedly([&] { return successRecoveryHandler.get_future(); });

    timers::mockReturnValueGetMonotonicSystemClock = 100;

    uint32_t cycleCount{3};
    while (cycleCount--)
    {

        recoveryNotification.cyclicTrigger();

        // Prove that the recovery notification is not in the final timeout state
        EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), false);

        // Prove that the recovery notification has connection to STM
        EXPECT_TRUE(recoveryNotification.hasProxy());

        // Prove that the recovery notification has a configuration available
        EXPECT_EQ(recoveryNotification.isNotificationConfigAvailable, true);

        usleep(cycleTimeUs);
    }
    // Back to idle after successful RecoveryAction
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);
}

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify behaviour with single invocation of cyclicTrigger: FInal timeout not reached and recovery
///   handler service is available**
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///   Setup   | Notification Config
///           |     ConfigNameName: "StmRecoveryNotification"
///           |     ServiceInstanceSpecifierPath:
///           |         "StmPublisherExe/RootSwComp_0/
///           |           SwCompPrototype_0/StmAdaptiveApp/PPortActionRedAlert"
///           |     Timeout: 2 seconds
///           | SupervisionErrorInfo
///           |     FailedProcessExecutionError: 0
///           |     FailedfunctionGroupInstanceSpecifier:
///           |                 "/RB/VRTE/Mode_Declaration_Groups/MachineState"
///           |     FailedSupervisionType: DeadlineSupervision
///     1     | Send the SupervisionErrorInfo                                   | SupervisionErrorInfo Available,
///           |                                                                 | currentState member
///           |                                                                 | is set to kSending
///           |                                                                 |
///     2     | Call the cyclicTrigger function                                 | Final Timeout state is not reached
///           |                                                                 | Recovery handler service is
///           |                                                                 | available
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, VerifyTimeoutNotReachedSingleTrigger)
{
    // Construction
    timers::NanoSecondType timeout{2000 * 1000 * 1000U};  // 2 sec

    recovery::NotificationConfig recoveryNotificationCfg;

    recoveryNotificationCfg.configName = "StmRecoveryNotification";
    recoveryNotificationCfg.serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert";
    recoveryNotificationCfg.timeout = timeout;

    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    recovery::supervision::proxy::s_mockEmptyServiceHandleContainer = false;
    ASSERT_TRUE(recoveryNotification.initProxy());

    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;
    testSupervisionErrorInfo.failedProcessExecutionError = 0U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision);

    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertNanoSecToMilliSec(_))
        .Times(AnyNumber())
        .WillRepeatedly(Return(1));

    // Send is actually only required one time, but cyclical call does not hurt
    recoveryNotification.send(testSupervisionErrorInfo);

    struct recovery::supervision::OutputRecoveryHandlerWrapper resultOfRecoveryHandler = {};
    resultOfRecoveryHandler.isSuccess = true;
    ara::core::Promise<recovery::supervision::OutputRecoveryHandlerWrapper> successRecoveryHandler;
    successRecoveryHandler.set_value(resultOfRecoveryHandler);
    EXPECT_CALL(*recovery::supervision::proxy::s_mockRecoveryActionProxy_p, RecoveryHandlerWrapper(_))
        .Times(1)
        .WillOnce([&] { return successRecoveryHandler.get_future(); });

    timers::mockReturnValueGetMonotonicSystemClock = 100;

    recoveryNotification.cyclicTrigger();

    // Prove that the recovery notification is not in the final timeout state
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), false);

    // Prove that the recovery notification has connection to STM
    EXPECT_TRUE(recoveryNotification.hasProxy());

    // Prove that the recovery notification has a configuration available
    EXPECT_EQ(recoveryNotification.isNotificationConfigAvailable, true);

    // Back to idle after successful RecoveryAction
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kIdle);
}

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that when recovery handler service is unavailable, final timeout is reached and currentState is
///   kTimeout when cyclicTrigger is invoked multiple times**
///
/// ========= ================================================================= =====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= =====================================
///   Setup   | Notification Config
///           |     ConfigNameName: "StmRecoveryNotification"
///           |     ServiceInstanceSpecifierPath:
///           |         "StmPublisherExe/RootSwComp_0/
///           |           SwCompPrototype_0/StmAdaptiveApp/PPortActionRedAlert"
///           |     Timeout: 2 seconds
///           | SupervisionErrorInfo
///           |     FailedProcessExecutionError: 0
///           |     FailedfunctionGroupInstanceSpecifier:
///           |                 "/RB/VRTE/Mode_Declaration_Groups/MachineState"
///           |     FailedSupervisionType: DeadlineSupervision
///     1     | Send the SupervisionErrorInfo                                   | SupervisionErrorInfo Available,
///           |                                                                 | currentState member
///           |                                                                 | is set to kSending
///     2     | Make Recovery Action Proxy as not available                     |
///           |                                                                 |
///     3     | Call the cyclicTrigger function multiple times                  | Final Timeout state is  reached
///           |                                                                 | from first call
///           |                                                                 | Recovery handler service
///           |                                                                 | is not available
///           |                                                                 | currentState is kTimeout
/// ========= ================================================================= =====================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, VerifyRecovHandlerServiceUnavailableTimeout)
{
    // Construction
    timers::NanoSecondType timeout{2000 * 1000 * 1000U};  // 2 sec
    useconds_t cycleTimeUs{1000 * 100};                   // 0.1 sec

    recovery::NotificationConfig recoveryNotificationCfg;

    recoveryNotificationCfg.configName = "StmRecoveryNotification";
    recoveryNotificationCfg.serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert";
    recoveryNotificationCfg.timeout = timeout;

    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    recovery::supervision::proxy::s_mockEmptyServiceHandleContainer = true;
    ASSERT_TRUE(recoveryNotification.initProxy());

    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;
    testSupervisionErrorInfo.failedProcessExecutionError = 0U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision);

    // Send is actually only required one time, but cyclical call does not hurt
    recoveryNotification.send(testSupervisionErrorInfo);

    // Prove that the recovery notification is trying to send
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kSending);

    timers::mockReturnValueGetMonotonicSystemClock = 100;

    logCheck.capture();
    uint32_t cycleCount{3};
    while (cycleCount--)
    {
        recoveryNotification.cyclicTrigger();

        // Prove that the recovery notification is in the final timeout state
        EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);

        // Prove that the recovery notification has no connection to STM
        EXPECT_FALSE(recoveryNotification.hasProxy());

        // Prove that the recovery notification has a configuration available
        EXPECT_EQ(recoveryNotification.isNotificationConfigAvailable, true);

        usleep(cycleTimeUs);
    }
    logCheck.expectLog(__LINE__, {"service is not available"}, true /*permissive*/);

    // Final timeout state reached
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
}

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that when recovery handler service is unavailable, final timeout is reached and currentState is
///   kTimeout when cyclicTrigger is invoked once**
///
/// ========= ================================================================= ======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ======================================
///   Setup   | Notification Config
///           |     ConfigNameName: "StmRecoveryNotification"
///           |     ServiceInstanceSpecifierPath:
///           |         "StmPublisherExe/RootSwComp_0/
///           |           SwCompPrototype_0/StmAdaptiveApp/PPortActionRedAlert"
///           |     Timeout: 2 seconds
///           | SupervisionErrorInfo
///           |     FailedProcessExecutionError: 0
///           |     FailedfunctionGroupInstanceSpecifier:
///           |                 "/RB/VRTE/Mode_Declaration_Groups/MachineState"
///           |     FailedSupervisionType: DeadlineSupervision
///     1     | Send the SupervisionErrorInfo                                   | SupervisionErrorInfo Available,
///           |                                                                 | currentState member
///           |                                                                 | is set to kSending
///           |                                                                 |
///     2     | Call the cyclicTrigger function                                 | Final Timeout state is  reached
///           |                                                                 | Recovery handler service
///           |                                                                 | is not available
///           |                                                                 |
///     3     | Make Recovery Action Proxy unavailable,                         | currentState member is set
///           |  recovery service unavailable                                   | to kTimeout
/// ========= ================================================================= ======================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, VerifyTimeoutReachedOnce)
{
    // Construction
    timers::NanoSecondType timeout{2000 * 1000 * 1000U};  // 2 sec

    recovery::NotificationConfig recoveryNotificationCfg;

    recoveryNotificationCfg.configName = "StmRecoveryNotification";
    recoveryNotificationCfg.serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert";
    recoveryNotificationCfg.timeout = timeout;

    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    recovery::supervision::proxy::s_mockEmptyServiceHandleContainer = true;
    ASSERT_TRUE(recoveryNotification.initProxy());

    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;
    testSupervisionErrorInfo.failedProcessExecutionError = 0U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision);

    // Send is actually only required one time, but cyclical call does not hurt
    recoveryNotification.send(testSupervisionErrorInfo);

    // Prove that the recovery notification is trying to send
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kSending);

    timers::mockReturnValueGetMonotonicSystemClock = 100;

    logCheck.capture();
    recoveryNotification.cyclicTrigger();
    logCheck.expectLog(__LINE__, {"service is not available"}, true /*permissive*/);

    // Prove that the recovery notification is in the final timeout state
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);

    // Prove that the recovery notification has no connection to STM
    EXPECT_FALSE(recoveryNotification.hasProxy());
    // Prove that the recovery notification has a configuration available
    EXPECT_EQ(recoveryNotification.isNotificationConfigAvailable, true);

    // Prove that the recovery notification is still in timeout state
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
}

/// @page RecoveryCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that when the Recovery Handler Weapper yields a failure result, final timeout is reached
///    and currentState is set to kTimeout**
///
/// ========== ================================================================= ====================================
/// Test Step  Description                                                         Expected Result
/// ========== ================================================================= ====================================
///   Setup    | Notification Config
///            |     ConfigNameName: "StmRecoveryNotification"
///            |     ServiceInstanceSpecifierPath:
///            |         "StmPublisherExe/RootSwComp_0/
///            |           SwCompPrototype_0/StmAdaptiveApp/PPortActionRedAlert"
///            |     Timeout: 2 seconds
///            | SupervisionErrorInfo
///            |     FailedProcessExecutionError: 0
///            |     FailedfunctionGroupInstanceSpecifier:
///            |                 "/RB/VRTE/Mode_Declaration_Groups/MachineState"
///            |     FailedSupervisionType: DeadlineSupervision
///     1      | Send the SupervisionErrorInfo                                   | SupervisionErrorInfo Available,
///            |                                                                 | currentState member
///            |                                                                 | is set to kSending
///     2      | Call the cyclicTrigger function                                 | Final Timeout state is  reached
///            |                                                                 | Recovery handler service
///            |                                                                 | is available
///     3      | Make RecoveryHandlerWrapper to give failure result              | warning is expected
///            |                                                                 | currentState is kTimeout
/// ========== ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(Recovery_SCT, VerifyRecoveryHandlerResponseFailure)
{
    s_mockInvalidateFuture = false;
    s_mockReturnNotReadyFuture = false;
    s_mockThrowExceptionFuture = false;

    // Construction
    timers::NanoSecondType timeout{2000 * 1000 * 1000U};  // 2 sec

    recovery::NotificationConfig recoveryNotificationCfg;

    recoveryNotificationCfg.configName = "StmRecoveryNotification";
    recoveryNotificationCfg.serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert";
    recoveryNotificationCfg.timeout = timeout;

    recovery::Notification recoveryNotification(recoveryNotificationCfg);
    recovery::supervision::proxy::s_mockEmptyServiceHandleContainer = false;
    ASSERT_TRUE(recoveryNotification.initProxy());

    recovery::supervision::SupervisionErrorInfo testSupervisionErrorInfo;
    testSupervisionErrorInfo.failedProcessExecutionError = 0U;
    testSupervisionErrorInfo.failedfunctionGroupInstanceSpecifier = "/RB/VRTE/Mode_Declaration_Groups/MachineState";
    testSupervisionErrorInfo.failedSupervisionType =
        static_cast<uint32_t>(ara::phm::TypeOfSupervision::DeadlineSupervision);

    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertNanoSecToMilliSec(_))
        .Times(AnyNumber())
        .WillRepeatedly(Return(1));

    // Send is actually only required one time, but cyclical call does not hurt
    recoveryNotification.send(testSupervisionErrorInfo);

    // Prove that the recovery notification is trying to send
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kSending);

    timers::mockReturnValueGetMonotonicSystemClock = 100;
    struct recovery::supervision::OutputRecoveryHandlerWrapper resultOfRecoveryHandler = {};
    resultOfRecoveryHandler.isSuccess = false;
    ara::core::Promise<recovery::supervision::OutputRecoveryHandlerWrapper> successRecoveryHandler;
    successRecoveryHandler.set_value(resultOfRecoveryHandler);
    EXPECT_CALL(*recovery::supervision::proxy::s_mockRecoveryActionProxy_p, RecoveryHandlerWrapper(_))
        .Times(1)
        .WillOnce([&] { return successRecoveryHandler.get_future(); });

    logCheck.capture();
    recoveryNotification.cyclicTrigger();
    logCheck.expectLog(__LINE__, {"Incorrect response received"}, true /*permissive*/);

    // Prove that the recovery notification is in the final timeout state
    EXPECT_EQ(recoveryNotification.isFinalTimeoutStateReached(), true);

    // Prove that the recovery notification has connection to STM
    EXPECT_TRUE(recoveryNotification.hasProxy());
    // Prove that the recovery notification has a configuration available
    EXPECT_EQ(recoveryNotification.isNotificationConfigAvailable, true);

    // Prove that the recovery notification isTrySending is still set
    EXPECT_EQ(recoveryNotification.currentState, recovery::Notification::State::kTimeout);
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    delete s_mockRecoveryActionInstance_p;
    delete s_mockRecoveryActionImpl_p;
    delete recovery::supervision::proxy::s_mockRecoveryActionProxy_p;
    delete recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p;

    delete timers::s_mockTimeConversion_p;

    return result;
}

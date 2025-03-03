//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "gmock/gmock.h"
#include "gtest/gtest.h"

extern int rb_phmd_main(int argc, char** argv);

#include <ara/core/core_error_domain.h>

#include "MockCycleTimeValidator.hpp"
#include "MockCycleTimer.hpp"
#include "MockExecutionClient.hpp"
#include "MockIProcessDataBaseClient.hpp"
#include "MockIProcessStateClient.hpp"
#include "MockISafetyLogger.hpp"
#include "MockInitialization.h"
#include "MockMachineConfigFactory.hpp"
#include "MockOsClock.hpp"
#include "MockPhmDaemon.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockPhmSignalHandler.hpp"
#include "MockProcessStateReader.hpp"
#include "MockWatchdogIf.hpp"
#include "bosch/vrte/saf/daemon/PhmSignalHandler.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"

using namespace bosch::vrte::saf;
using namespace bosch::vrte::saf::daemon;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Exactly;
using ::testing::InSequence;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::Throw;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of rb-phmd (main)
///
/// @page rb-phmdUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Phmd_UT
///      :id: TS_CLASS_RB-PHMD
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_DAEMON,
///         DD_SIGNAL_HANDLER_STARTUP
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of rb-phmd (main).
///
///      **Test Design**
///
///          Google test with mocked interfaces for rb-phmd (main).
///
///      **Test cases**
///
///      .. doxygenpage:: rb-phmdUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
const factory::MachineConfigFactory::SupervisionBufferConfig defaultBufferConfig{};
class Phmd_UT : public ::testing::Test
{
protected:
    Phmd_UT()
    {
    }
    void SetUp()
    {
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled).WillRepeatedly(Return(false));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getCycleTimeInNs).WillRepeatedly(Return(10));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig())
            .WillRepeatedly(ReturnRef(defaultBufferConfig));
    }
    void TearDown()
    {
    }
    ~Phmd_UT()
    {
    }
    test::LogCheck logCheck;

private:
};

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify ara core de-/initialize behavior**
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           return from main()
/// ========= ===================================================================== =========================
///     1     Valid initialization and termination                                  0
///     2     Error ara core initialize                                             1
///     3     Error ara core deinitialize                                           1
///     4     Error phmdaemon initialize                                            1
///     5     Valid termination for help request                                    0
///     6     Valid termination for version request                                 0
///     7     Error : std exception scenario                                        1
///     8     Error : catch all exception scenario                                  1
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, VerifyAraCoreDeAndInitializeReaction)
{
    EXPECT_CALL(*daemon::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
    std::shared_ptr<AraCoreInitializationMock> araCoreInitMock{std::make_shared<AraCoreInitializationMock>()};
    araCoreInitializationMock_ptr = araCoreInitMock;
    ara::core::Result<void> returnOk;
    ara::core::Result<void> returnError;
    ara::core::CoreErrc error(ara::core::CoreErrc::kInvalidArgument);
    returnError.EmplaceError(error);
    char name[] = {"rb-phmd"};
    char* argv[] = {name};

    {
        // Step 1: Valid initialization and termination
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _))
            .WillOnce(Return(10 * 1000 * 1000));
        EXPECT_CALL(*timers::s_mockCycleTimer_p, init(_)).WillOnce(Return(10000000));
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_))
            .WillOnce(Return(1 * 1000 * 1000));
        EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, init(_, _)).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*ara::exec::s_mockExecutionClient_p, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(returnOk));
        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).WillOnce(Return(true));
        EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, enable()).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, disable()).Times(1);
        daemon::PhmSignalHandler::receivedTerminationSignal = true;
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnOk));

        logCheck.capture();
        EXPECT_EQ(rb_phmd_main(1, argv), 0);
        logCheck.expectLogs(__LINE__, {{"INFO", "Phm Daemon", "periodicity"},
                                       {"DEBUG", "Phm Daemon", "accuracy", "system clock"},
                                       {"DEBUG", "Phm Daemon", "Initialization took"}});
    }

    {
        // Step 2: Error ara core initialize
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnError));
        logCheck.capture();
        EXPECT_EQ(rb_phmd_main(1, argv), EXIT_FAILURE);
        logCheck.expectLogs(__LINE__, {});
    }

    {
        // Step 3: Error ara core deinitialize
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _))
            .WillOnce(Return(10 * 1000 * 1000));
        EXPECT_CALL(*timers::s_mockCycleTimer_p, init(_)).WillOnce(Return(10000000));
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_))
            .WillOnce(Return(1 * 1000 * 1000));
        EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, init(_, _)).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*ara::exec::s_mockExecutionClient_p, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(returnOk));
        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).WillOnce(Return(true));
        EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, enable()).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, disable()).Times(1);
        daemon::PhmSignalHandler::receivedTerminationSignal = true;
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnError));

        logCheck.capture();
        EXPECT_EQ(rb_phmd_main(1, argv), EXIT_FAILURE);
        logCheck.expectLogs(__LINE__, {{"INFO", "Phm Daemon", "periodicity"},
                                       {"DEBUG", "Phm Daemon", "accuracy", "system clock"},
                                       {"DEBUG", "Phm Daemon", "Initialization took"}});
    }
    {
        // Step 4: Error PhmDaemon initialization
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Return(false));
        daemon::PhmSignalHandler::receivedTerminationSignal = true;
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnOk));

        logCheck.capture();
        EXPECT_EQ(rb_phmd_main(1, argv), EXIT_FAILURE);
        logCheck.expectLogs(__LINE__, {{"ERROR", "PHM Daemon", "Initialization", "failed", "terminated"}});
    }
    {
        // Step 5: Valid termination for help request
        char help[] = {"-h"};
        char* argv_help[] = {name, help};
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        daemon::PhmSignalHandler::receivedTerminationSignal = true;
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnOk));

        logCheck.capture();
        EXPECT_EQ(rb_phmd_main(2, argv_help), 0);
        logCheck.expectLogs(__LINE__, {{"Syntax"}, {"Options"}, {"INFO", "PHM Daemon", "exit"}}, true /*permissive*/);
    }
    {
        // Step 6: Valid termination for version request
        char version[] = {"-v"};
        char* argv_version[] = {name, version};
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        daemon::PhmSignalHandler::receivedTerminationSignal = true;
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnOk));

        logCheck.capture();
        EXPECT_EQ(rb_phmd_main(2, argv_version), 0);
        logCheck.expectLogs(__LINE__, {{"Adaptive"}, {"rb-phmd"}, {"INFO", "PHM Daemon", "exit"}}, true /*permissive*/);
    }
    {
        // Step 7: Error : std exception scenario
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        std::bad_alloc badAllocException;
        EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Throw(badAllocException));

        logCheck.capture();
        EXPECT_EQ(rb_phmd_main(1, argv), EXIT_FAILURE);
        logCheck.expectLogs(__LINE__, {});
    }
    {
        // Step 8: Error : catch all exception scenario
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Throw(10));

        logCheck.capture();
        EXPECT_EQ(rb_phmd_main(1, argv), EXIT_FAILURE);
        logCheck.expectLogs(__LINE__, {});
    }
}

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify error handling after erroneous signal handler registration**
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           return from main()
/// ========= ===================================================================== =========================
///     1     Simulate erroneous signal handler registration                                 1
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, VerifySignalHandler)
{
    char name[] = {"rb-phmd"};
    char* argv[] = {name};

    EXPECT_CALL(*daemon::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillOnce(Return(false));
    EXPECT_EQ(rb_phmd_main(1, argv), EXIT_FAILURE);
}
}  // namespace unittests
}  // namespace tests

/* main function of test script */
int main(int argc, char** argv)
{
    /* The following line must be executed to initialize Google Mock
     * (and Google Test) before running the tests. */
    ::testing::InitGoogleMock(&argc, argv);

    int retval{RUN_ALL_TESTS()};

    delete daemon::s_mockPhmDaemon_p;
    delete daemon::s_stubOsClockInterface_p;
    delete timers::s_mockCycleTimeValidator_p;
    delete timers::s_mockCycleTimer_p;
    delete timers::s_stubOsClockInterface_p;
    delete ara::exec::s_mockExecutionClient_p;
    delete watchdog::s_mockWatchdogIf_p;
    delete factory::s_mockMachineConfigFactory_p;
    delete daemon::s_mockPhmSignalHandler_p;
    return retval;
}

//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2020-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "gmock/gmock.h"
#include "gtest/gtest.h"

extern int rb_phmd_main(int argc, char** argv);

#include <ara/core/core_error_domain.h>

#include "MockCycleTimeValidator.hpp"
#include "MockCycleTimer.hpp"
#include "MockExecutionClient.hpp"
#include "MockInitialization.h"
#include "MockMachineConfigFactory.hpp"
#include "MockOsClock.hpp"
#include "MockPhmDaemon.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockPhmSignalHandler.hpp"
#include "MockProcessDataBaseClient.hpp"
#include "MockProcessStateClient.hpp"
#include "MockProcessStateReader.hpp"
#include "MockWatchdogIf.hpp"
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

// clang-format off
/// @brief Unit Test of rb-phmd (main)
///
/// @page rb-phmdUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Phmd_UT
///      :id: TS_UT_RB-PHMD
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_DAEMON,
///         DD_SIGNAL_HANDLER_STARTUP
///      :tags:
///         no_test_req_based,
///         no_test_boundary,
///         test_equi_class,
///         test_fault_inj,
///         test_interface
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of rb-phmd (main).
///
///      **Test Design**
///
///          Google test with mocked interfaces for rb-phmd (main).
///
///      **Test Method Rationales**
///
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------+
///        | main() phase                  | Test Method     | Details                                    | Test case reference                          |
///        +===============================+=================+============================================+==============================================+
///        | | Initialization              | Equivalence,    | | - Success                                | | `ValidInitializationAndTermination`_       |
///        | | - setup initial signal      | Fault Injection,| | - Error: Ignore terminate signals        | | `ErrorIgnoreTerminateSignals`_             |
///        | |   handling                  | Interface       |                                            | |                                            |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------+
///        | | Initialization              | Equivalence,    | | - Success                                | | `ValidInitializationAndTermination`_       |
///        | | - initialize ara core       | Fault Injection,| | - Error: ara core initialize fails       | | `ErrorAraCoreInitialize`_                  |
///        |                               | Interface       |                                            | |                                            |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------+
///        | | Initialization              | Equivalence,    | | - Success                                | |                                            |
///        | | - initialize daemon         | Fault Injection,| |   - Start cyclic execution               | | `ValidInitializationAndTermination`_       |
///        |                               | Interface       | |   - Request help/version                 | | `HelpAndVersionRequest`_                   |
///        |                               |                 | | - Error: daemon initialize fails         | | `ErrorDaemonInitialize`_                   |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------+
///        | Start cyclic task             | Equivalence,    | | - Success                                | | `ValidInitializationAndTermination`_       |
///        |                               | Fault Injection,| | - Error: start cyclic task fails         | | `ErrorStartCyclic`_                        |
///        |                               | Interface       |                                            |                                              |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------+
///        | Shutdown                      | Equivalence,    | | - Success                                | | `ValidInitializationAndTermination`_       |
///        |                               | Fault Injection,| | - Error: ara core deinitialize fails     | | `ErrorAraCoreDeinitialize`_                |
///        |                               | Interface       |                                            |                                              |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------+
///        | Exception handling            | Equivalence,    | | - Error: std::bad_alloc exception        | | `ErrorException`_                          |
///        |                               | Fault Injection | | - Error: non std::exception              | | `ErrorException`_                          |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------+
///
///          As there are no dedicated requirements for this class, requirements based testing method is not applicable.
///          Boundary testing for forwarding argc, argv values is not beneficial here as they are not used in any
///          computation but just forwarded to another class.
///
///      **Test cases**
///
///      .. doxygenpage:: rb-phmdUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
const factory::MachineConfigFactory::SupervisionBufferConfig defaultBufferConfig{};
class Phmd_UT : public ::testing::Test
{
protected:
    Phmd_UT()
    {
        araCoreInitMock = std::make_shared<AraCoreInitializationMock>();
        araCoreInitializationMock_ptr = araCoreInitMock;
    }
    void SetUp() override
    {
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled).WillRepeatedly(Return(false));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getCycleTimeInNs).WillRepeatedly(Return(10));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig())
            .WillRepeatedly(ReturnRef(defaultBufferConfig));
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(daemon::s_mockPhmDaemon_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(daemon::s_stubOsClockInterface_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_mockCycleTimeValidator_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_mockCycleTimer_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_stubOsClockInterface_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ara::exec::s_mockExecutionClient_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(watchdog::s_mockWatchdogIf_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(factory::s_mockMachineConfigFactory_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(common::s_mockPhmSignalHandler_p));
    }
    ~Phmd_UT()
    {
    }

    int main_default_args()
    {
        char name[] = {"rb-phmd"};
        char* argv[] = {name};
        return rb_phmd_main(1, argv);
    }

    std::shared_ptr<AraCoreInitializationMock> araCoreInitMock{};
    test::LogCheck logCheck;

private:
};

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ValidInitializationAndTermination`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           return from main()
/// ========= ===================================================================== =========================
///     1     | Invoke PHM Daemon main() with:                                      EXIT_SUCCESS (0)
///           | - No arguments (default)
///           | - Terminate request (simulate SigTerm)
///           | - Fault injection: none
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, ValidInitializationAndTermination)
{
    ara::core::Result<void> returnOk;
    common::PhmSignalHandler::receivedTerminationSignal = true;

    EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
    EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
    EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
    EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _))
        .WillOnce(Return(10 * 1000 * 1000));
    EXPECT_CALL(*timers::s_mockCycleTimer_p, init(_)).WillOnce(Return(10000000));
    EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).WillOnce(Return(1 * 1000 * 1000));
    EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, init(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*ara::exec::s_mockExecutionClient_p, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(returnOk));
    EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).WillOnce(Return(42 * 1000 * 1000));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(42 * 1000 * 1000)).Times(1);
    EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, enable()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, disable()).Times(1);
    EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnOk));

    logCheck.capture();
    EXPECT_EQ(main_default_args(), 0);
    logCheck.expectLogs(__LINE__, {{"INFO", "Phm Daemon", "periodicity"},
                                   {"DEBUG", "Phm Daemon", "accuracy", "system clock"},
                                   {"DEBUG", "Phm Daemon", "Initialization took"},
                                   {"INFO", "Phm Daemon", "Received termination request"}});
}

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ErrorAraCoreInitialize`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           return from main()
/// ========= ===================================================================== =========================
///     1     | Invoke PHM Daemon main() with:                                      EXIT_FAILURE (1)
///           | - No arguments (default)
///           | - Terminate request (simulate SigTerm)
///           | - Fault injection: ara core initialize fails
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, ErrorAraCoreInitialize)
{
    ara::core::Result<void> returnError;
    ara::core::CoreErrc error(ara::core::CoreErrc::kInvalidArgument);
    returnError.EmplaceError(error);

    EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
    EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnError));

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {});
}

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`HelpAndVersionRequest`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           return from main()
/// ========= ===================================================================== =========================
///     1     | Invoke PHM Daemon main() with:                                      | EXIT_SUCCESS (0)
///           | - Arguments: -h                                                     | Help is written to
///           | - Terminate request (simulate SigTerm)                                std::out
///           | - Fault injection: none
///     2     | Invoke PHM Daemon main() with:                                      | EXIT_SUCCESS (0)
///           | - Arguments: -v                                                     | Version is written to
///           | - Terminate request (simulate SigTerm)                                std::out
///           | - Fault injection: none
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, HelpAndVersionRequest)
{
    char name[] = {"rb-phmd"};
    ara::core::Result<void> returnOk;
    common::PhmSignalHandler::receivedTerminationSignal = true;

    // Step 1
    {
        EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnOk));

        logCheck.capture();
        char help[] = {"-h"};
        char* argv_help[] = {name, help};
        EXPECT_EQ(rb_phmd_main(2, argv_help), 0);
        logCheck.expectLogs(__LINE__, {{"Syntax"}, {"Options"}, {"INFO", "Phm Daemon", "exit"}}, true /*permissive*/);
    }
    // Step 2
    {
        EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnOk));

        logCheck.capture();
        char version[] = {"-v"};
        char* argv_version[] = {name, version};
        EXPECT_EQ(rb_phmd_main(2, argv_version), 0);
        logCheck.expectLogs(__LINE__, {{"Adaptive"}, {"rb-phmd"}, {"INFO", "Phm Daemon", "exit"}}, true /*permissive*/);
    }
}

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ErrorDaemonInitialize`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           return from main()
/// ========= ===================================================================== =========================
///     1     | Invoke PHM Daemon main() with:                                      EXIT_FAILURE (1)
///           | - No arguments (default)
///           | - Terminate request (simulate SigTerm)
///           | - Fault injection: PhmDaemon initialize fails
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, ErrorDaemonInitialize)
{
    ara::core::Result<void> returnOk;
    common::PhmSignalHandler::receivedTerminationSignal = true;

    EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
    EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
    EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
    EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnOk));

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Phm Daemon", "Initialization", "failed"}});
}

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ErrorStartCyclic`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           return from main()
/// ========= ===================================================================== =========================
///     1     | Invoke PHM Daemon main() with:                                      EXIT_FAILURE (1)
///           | - No arguments (default)
///           | - Terminate request (simulate SigTerm)
///           | - Fault injection: PhmDaemon start cyclic fails
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, ErrorStartCyclic)
{
    ara::core::Result<void> returnOk;
    common::PhmSignalHandler::receivedTerminationSignal = true;

    EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
    EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
    EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
    EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _))
        .WillOnce(Return(10 * 1000 * 1000));
    EXPECT_CALL(*timers::s_mockCycleTimer_p, init(_)).WillOnce(Return(10000000));
    EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).WillOnce(Return(1 * 1000 * 1000));
    EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, init(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*ara::exec::s_mockExecutionClient_p, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(returnOk));
    EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).WillOnce(Return(0));
    EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, enable()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnOk));

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Phm Daemon", "Start of cyclic execution failed."}}, true);
}

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ErrorAraCoreDeinitialize`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           return from main()
/// ========= ===================================================================== =========================
///     1     | Invoke PHM Daemon main() with:                                      EXIT_FAILURE (1)
///           | - No arguments (default)
///           | - Terminate request (simulate SigTerm)
///           | - Fault injection: ara core deinitialize fails
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, ErrorAraCoreDeinitialize)
{
    ara::core::Result<void> returnOk;
    ara::core::Result<void> returnError;
    ara::core::CoreErrc error(ara::core::CoreErrc::kInvalidArgument);
    returnError.EmplaceError(error);
    common::PhmSignalHandler::receivedTerminationSignal = true;

    EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
    EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
    EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
    EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _))
        .WillOnce(Return(10 * 1000 * 1000));
    EXPECT_CALL(*timers::s_mockCycleTimer_p, init(_)).WillOnce(Return(10000000));
    EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).WillOnce(Return(1 * 1000 * 1000));
    EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, init(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*ara::exec::s_mockExecutionClient_p, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(returnOk));
    EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).WillOnce(Return(42 * 1000 * 1000));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(42 * 1000 * 1000)).Times(1);
    EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, enable()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*watchdog::s_mockWatchdogIf_p, disable()).Times(1);
    common::PhmSignalHandler::receivedTerminationSignal = true;
    EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillOnce(Return(returnError));

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"INFO", "Phm Daemon", "periodicity"},
                                   {"DEBUG", "Phm Daemon", "accuracy", "system clock"},
                                   {"DEBUG", "Phm Daemon", "Initialization took"},
                                   {"INFO", "Phm Daemon", "Received termination request"}});
}

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ErrorException`
///
/// ========= ===================================================================== =========================
/// Test Step Description                                                           return from main()
/// ========= ===================================================================== =========================
///     1     | Invoke PHM Daemon main() with:                                      EXIT_FAILURE (1)
///           | - No arguments (default)
///           | - Terminate request (simulate SigTerm)
///           | - Fault injection: cause std::bad_alloc exception
///     1     | Invoke PHM Daemon main() with:                                      EXIT_FAILURE (1)
///           | - No arguments (default)
///           | - Terminate request (simulate SigTerm)
///           | - Fault injection: cause non std::exception (throw e.g. type int)
/// ========= ===================================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, ErrorException)
{
    ara::core::Result<void> returnOk;
    std::bad_alloc badAllocException;

    // Step 1
    {
        EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Throw(badAllocException));

        logCheck.capture();
        EXPECT_EQ(main_default_args(), EXIT_FAILURE);
        logCheck.expectLogs(__LINE__, {});
    }
    // Step 2
    {
        EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillRepeatedly(Return(true));
        EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).WillOnce(Return(returnOk));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*daemon::s_mockPhmDaemon_p, construct(_)).Times(1).WillOnce(Throw(10));

        logCheck.capture();
        EXPECT_EQ(main_default_args(), EXIT_FAILURE);
        logCheck.expectLogs(__LINE__, {});
    }
}

/// @page rb-phmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ErrorIgnoreTerminateSignals`
///
/// ========= ====================================================== =========================
/// Test Step Description                                            Expected result main()
/// ========= ====================================================== =========================
///     1     | Invoke PHM Daemon main() with:                       EXIT_FAILURE (1)
///           | - No arguments (default)
///           | - Fault injection: Ignore termination signals fails
/// ========= ====================================================== =========================
///
/// @endverbatim
/// @}
TEST_F(Phmd_UT, ErrorIgnoreTerminateSignals)
{
    char name[] = {"rb-phmd"};
    char* argv[] = {name};

    EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).WillOnce(Return(false));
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

    delete ara::exec::s_mockExecutionClient_p;
    delete common::s_mockPhmSignalHandler_p;
    delete daemon::s_mockPhmDaemon_p;
    delete daemon::s_stubOsClockInterface_p;
    delete factory::s_mockMachineConfigFactory_p;
    delete ifexm::s_mockProcessStateReader_p;
    delete timers::s_mockCycleTimeValidator_p;
    delete timers::s_mockCycleTimer_p;
    delete timers::s_stubOsClockInterface_p;
    delete watchdog::s_mockWatchdogIf_p;

    return retval;
}

//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "MockCycleTimeValidator.hpp"
#include "MockCycleTimer.hpp"
#include "MockExecutionClient.hpp"
#include "MockLogical.hpp"
#include "MockMachineConfigFactory.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockPhmSignalHandler.hpp"
#include "MockProcessDataBaseClient.hpp"
#include "MockProcessStateClient.hpp"
#include "MockProcessStateReader.hpp"
#include "MockSwClusterHandler.hpp"
#include "MockTimeConversion.hpp"
#include "MockWatchdogIf.hpp"
#include "bosch/vrte/saf/daemon/PhmDaemon.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "errno.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"
#include "mock_flatcfg.h"
#include "posix/MockOsClockInterface.hpp"

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Eq;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::NiceMock;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;

using namespace bosch::vrte::saf;
using namespace bosch::vrte::saf::daemon;

/// @brief To compare two struct timespec objects for equality
///
/// @details Used for comparison of two struct timespec objects
/// within GTest: e.g. EXPECT_EQ(timespec1, timespec2)
/// @remark Must be placed outside of any nested namespace
bool operator==(const struct timespec& a, const struct timespec& b)
{
    return (a.tv_sec == b.tv_sec) && (a.tv_nsec == b.tv_nsec);
}
namespace tests
{
namespace unittests
{

namespace
{

using MockAtomic = bosch::vrte::saf::timers::MockAtomic;
}  // namespace

using bosch::vrte::saf::watchdog::MockWatchdogIf;

// clang-format off
/// @brief Unit Test of PhmDaemon class
///
/// @page PhmDaemonUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PhmDaemon_UT
///      :id: TS_UT_DAEMON-PHMDAEMON
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_DAEMON
///      :tags:
///         test_equi_class,
///         test_req_based,
///         no_test_boundary,
///         test_interface,
///         test_fault_inj,
///         test_SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036,
///         test_SWS_SAF_PHM_DAEMON_EXM_PROCESS_STATE_ERROR_00037,
///         test_SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038,
///         test_SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004,
///         test_SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018,
///         test_SWS_SAF_PHM_DAEMON_DOES_NOT_CALL_WATCHDOG_DISABLE_WHEN_KILLED_00006,
///         test_SWS_PHM_00104,
///         test_SWS_PHM_00105,
///         test_SWS_PHM_00106
///
///      **Test Scope**
///
///          This unit test case is to verify the creation, deletion and usage of PhmDaemon objects.
///
///      **Test Design**
///
///          Google test with mocked interfaces for PhmDaemon class.
///
///      **Test Method Rationales**
///
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | Method                        | Test Method     | Details                                    | Test case reference                                                       |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | Constructor                   | Equivalence,    | | Constructor only initializes members.    | | All test cases                                                          |
///        |                               | Interface,      | | - success                                | | All test cases                                                          |
///        |                               | Fault Injection | | - failure (pass through of exception)    | | Absence of catch block is not tested. Only noexcept(false) specifier    |
///        |                               |                 |                                            | | is checked `VerifyDaemonExceptionSpecifier`_                            |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | init()                        | Equivalence,    | | - success                                | |                                                                         |
///        |                               | Interface,      | |   - termination is enabled               | | `VerifyInitPhaseSuccess`_                                               |
///        |                               | Fault Injection | |   - termination is disabled              | | `VerifyInitPhaseSuccess`_                                               |
///        |                               |                 | | - failure                                | |                                                                         |
///        |                               |                 | |   - machine config init                  | | `VerifyDaemonInitFailure`_                                              |
///        |                               |                 | |   - Process State Reader                 | | `VerifyExmInitFailed`_                                                  |
///        |                               |                 | |   - signal handler                       | | `VerifyDaemonInitFailure`_                                              |
///        |                               |                 | |   - cycletimer                           | | `VerifyDaemonInitFailure`_                                              |
///        |                               |                 | |   - construct (SwClusters)               | | `VerifyDaemonInitFailure`_                                              |
///        |                               |                 | |   - watchdog init                        | | `VerifyDaemonInitFailure`_                                              |
///        |                               |                 | |   - watchdog enable                      | | `VerifyDaemonInitFailure`_                                              |
///        |                               |                 | |   - ConstructFlatCfgFactory              | | `VerifyDaemonInitFailure`_                                              |
///        |                               |                 | |                                          | | `VerifyDaemonInitInCaseOfconstructWorkersFailed`_                       |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///        | startCyclicExec()             | Equivalence,    | | - success                                | |                                                                         |
///        |                               | Interface,      | |   - watchdog disable                     | | `VerifyCyclicPhase_AbortSleepIfTerminationSignalReceived`_              |
///        |                               | Fault Injection | |   - Recovery action timeout              | | `FiresWatchdogInCaseOfRecoveryActionTimeout`_                           |
///        |                               |                 | |   - Process reader fails                 | | `FiresWatchdogInCaseOfProcessStateReaderFailed`_                        |
///        |                               |                 | |   - Report execution state               | | `VerifyExmReporting`_                                                   |
///        |                               |                 | |   - Timer Sleep                          | | `VerifySleepTimer`_                                                     |
///        |                               |                 | |   - Max Timer                            | | `VerifyCyclicPhaseInvalidClock`_                                        |
///        |                               |                 | | - failure                                | |                                                                         |
///        |                               |                 | |   - Cyclic Timer Start                   | | `CyclicExecutionInCaseOfTimerStartFailed`_                              |
///        +-------------------------------+-----------------+--------------------------------------------+---------------------------------------------------------------------------+
///
///          Note:
///
///          - Boundary testing is not applicable for above listed API because most of configuration elements are only forwarded. (configuration is read via
///            mocked classes and forwarded to mocked classes). All relevent configuration elements are covered by equivalence classes.
///
///      **Test cases**
///
///      .. doxygenpage:: PhmDaemonTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class PhmDaemon_UT : public ::testing::Test
{
public:
    PhmDaemon_UT()
    {
    }

    void SetUp() override
    {
        mockFlatCfgPtr = new MockFlatCfg();

        // successfulExmClient always succeeds reporting
        ON_CALL(successfulExMClient, ReportExecutionState(_)).WillByDefault(Return(ara::core::Result<void>()));

        timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;
    }

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_mockCycleTimer_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessStateReader_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(daemon::s_mockSwClusterHandler_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_mockCycleTimeValidator_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_stubOsClockInterface_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(factory::s_mockMachineConfigFactory_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(common::s_mockPhmSignalHandler_p));

        delete mockFlatCfgPtr;
    }

    /// @brief Creates a daemon object with preset expectations
    /// @param[in] watchdog  The watchdog to pass to the daemon
    /// @return Daemon object
    std::unique_ptr<PhmDaemon> createDaemon(std::unique_ptr<watchdog::IWatchdogIf> watchdog)
    {
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(cycleTime, _))
            .WillOnce(Return(cycleTime));
        EXPECT_CALL(*timers::s_mockCycleTimer_p, init(cycleTime)).WillOnce(Return(cycleTime));
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).WillOnce(Return(accuracy));

        auto daemon = std::make_unique<PhmDaemon>(
            mockOsClock_, bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
            std::move(watchdog));

        return daemon;
    }

    /// @brief Creates an already initialized daemon object
    /// This daemon can be used for tests concerning the cyclic execution
    /// @param[in] watchdog  The watchdog to pass to the daemon
    /// @param[in] swClusters The software cluster names to return from getSwClusterList()
    /// @param[in] allowDaemonTermination The boolean to return from isPhmShutdownEnabled()
    /// @return Initialized daemon object
    std::unique_ptr<PhmDaemon> createInitializedDaemon(std::unique_ptr<watchdog::IWatchdogIf> watchdog,
                                                       ara::core::Vector<ara::core::String> swClusters,
                                                       bool allowDaemonTermination = false)
    {
        auto daemon = createDaemon(std::move(watchdog));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled())
            .WillOnce(Return(allowDaemonTermination));
        if (allowDaemonTermination)
        {
            EXPECT_CALL(*common::s_mockPhmSignalHandler_p, registerHandler()).WillOnce(Return(true));
        }
        else
        {
            EXPECT_CALL(*common::s_mockPhmSignalHandler_p, registerHandler()).Times(0);
        }
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getCycleTimeInNs()).WillOnce(Return(cycleTime));
        factory::MachineConfigFactory::SupervisionBufferConfig config{};
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig()).WillOnce(ReturnRef(config));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, init()).Times(1).WillOnce(Return(true));
        ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterResult(swClusters);
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(getSwClusterResult));

        if (swClusters.size() > 0)
        {
            EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, constructWorkers(_, _, config))
                .Times(static_cast<int>(swClusters.size()))
                .WillRepeatedly(Return(true));
        }

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kNoError, daemon->init(argc, argv));

        std::vector<std::vector<std::string>> expectedLogs{};
        if (swClusters.size() == 0)
        {
            expectedLogs.push_back({"WARN", "starting without any software cluster"});
        }
        expectedLogs.push_back({"INFO", "Phm Daemon", "periodicity"});
        expectedLogs.push_back({"DEBUG", "Phm Daemon", "accuracy", "system clock"});
        logCheck.expectLogs(__LINE__, expectedLogs);
        return daemon;
    }

    test::LogCheck logCheck;

protected:
    MockOsClockInterface mockOsClock_{};
    const uint64_t cycleTime{20000000};
    const uint64_t accuracy{1000000};
    std::uint64_t nsOverDeadline{0};
    NiceMock<ara::exec::MockExecutionClient> successfulExMClient{};
};

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify throw specification for public methods of phm daemon**
///
/// _`VerifyDaemonExceptionSpecifier`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                            Expected Result of noexcept
/// ========= ============================================================= ================================
///    1      Check noexcept specification for PhmDaemon()                  false
///    2      Check noexcept specification for init()                       false
///    3      Check noexcept specification for startCyclicExec()            true
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, VerifyDaemonExceptionSpecifier)
{
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    auto daemon = std::make_unique<PhmDaemon>(
        mockOsClock_, bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
        std::move(mockWatchdogIf));

    // 1
    EXPECT_FALSE((std::is_nothrow_constructible<PhmDaemon, bosch::vrte::saf::timers::OsClockInterface&,
                                                bosch::vrte::saf::logging::PhmLogger&,
                                                std::unique_ptr<watchdog::IWatchdogIf>>::value));

    // 2
    char* argv[]{};
    int argc{};
    EXPECT_EQ(noexcept(daemon->init(argc, argv)), false);

    // 3
    ara::exec::ExecutionClient client{};
    std::atomic<bool> terminateSignal{};
    EXPECT_EQ(noexcept(daemon->startCyclicExec(client, terminateSignal)), true);
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`VerifyInitPhaseSuccess`
/// | :need:`SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///     1     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 | kNoError with:
///           | - simulate machine config with termination enabled              |  - cycleTime:20000000
///           |                                                                 |  - accuracy:1000000
///           |                                                                 |  - Signal handler registered
///     2     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 | kNoError with:
///           | - simulate machine config with termination disabled             |  - cycleTime:20000000
///           |                                                                 |  - accuracy:1000000
///           |                                                                 |  - No Signal handler registered
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, VerifyInitPhaseSuccess)
{
    // 1.
    {
        const bool isTerminationEnabled = true;
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
        EXPECT_CALL(*mockWatchdogIf, enable).WillOnce(Return(true));

        ara::core::Vector<ara::core::String> noSwClusters = {};
        createInitializedDaemon(std::move(mockWatchdogIf), noSwClusters, isTerminationEnabled);
    }
    // 2.
    {
        const bool isTerminationEnabled = false;
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
        EXPECT_CALL(*mockWatchdogIf, enable).WillOnce(Return(true));

        ara::core::Vector<ara::core::String> noSwClusters = {};
        createInitializedDaemon(std::move(mockWatchdogIf), noSwClusters, isTerminationEnabled);
    }
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`VerifyDaemonInitFailure`
///
/// ========= ================================================================= ======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ======================================
///     1     | Invoke PhmDaemon::init(2, {"./filename", "-v"}) with:           | kPrintHelpOrVersion:
///           | - print version info                                            |  - cycletimers not invoked
///     2     | Invoke PhmDaemon::init(2, {"./filename", "-h"}) with:           | kPrintHelpOrVersion:
///           | - print help                                                    |  - cycletimers not invoked
///     3     | Invoke PhmDaemon::init(2, {"./filename", "-k"}) with:           | kParsingError:
///           | - simulate invalid commandline argument                         |  - cycletimers not invoked
///     4     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 | kMachineConfigInitFailed
///           | - simulate failed loading of MachineConfigFactory               |
///     5     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 | kSignalHandlerRegistrationFailed
///           | - simulate failure to register signal handler                   |
///     6     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 | kCycleTimeInitFailed
///           | - simulate failure with cycletimer                              |
///     7     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 | kConstructFlatCfgFactoryFailed
///           | - simulate failure in Process State Reader                      |
///     8     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 | kConstructFlatCfgFactoryFailed
///           | - simulate invalid SwClusterList                                |
///     9     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 | kWatchdogInitFailed
///           | - simulate failure in watchdog initialization                   |
///    10     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 | kWatchdogEnableFailed
///           | - simulate failure in enabling watchdog                         |
/// ========= ================================================================= ======================================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, VerifyDaemonInitFailure)
{
    // 1.
    {
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*mockWatchdogIf, enable).Times(0);
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).Times(0);

        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _)).Times(0);
        EXPECT_CALL(*timers::s_mockCycleTimer_p, init(_)).Times(0);
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).Times(0);
        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), const_cast<char*>("-v"), nullptr};
        int argc{2};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kPrintHelpOrVersion, daemon.init(argc, argv));
        logCheck.expectLogs(__LINE__, {{"Adaptive"}, {"rb-phmd"}}, true /*permissive*/);
    }
    // 2.
    {
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*mockWatchdogIf, enable).Times(0);

        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).Times(0);
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _)).Times(0);
        EXPECT_CALL(*timers::s_mockCycleTimer_p, init(_)).Times(0);
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).Times(0);
        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), const_cast<char*>("-h"), nullptr};
        int argc{2};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kPrintHelpOrVersion, daemon.init(argc, argv));
        logCheck.expectLogs(__LINE__, {{"Syntax"}, {"Options"}}, true /*permissive*/);
    }
    // 3.
    {
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*mockWatchdogIf, enable).Times(0);

        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).Times(0);
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _)).Times(0);
        EXPECT_CALL(*timers::s_mockCycleTimer_p, init(_)).Times(0);
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).Times(0);
        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), const_cast<char*>("-k"), nullptr};
        int argc{2};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kParsingError, daemon.init(argc, argv));
        logCheck.expectLogs(__LINE__, {{"Syntax"}, {"Options"}}, true /*permissive*/);
    }
    // 4.
    {
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(false));

        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        EXPECT_EQ(PhmDaemon::EInitCode::kMachineConfigInitFailed, daemon.init(argc, argv));
    }
    // 5.
    {
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled()).WillOnce(Return(true));
        EXPECT_CALL(*common::s_mockPhmSignalHandler_p, registerHandler()).WillOnce(Return(false));

        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        EXPECT_EQ(PhmDaemon::EInitCode::kSignalHandlerRegistrationFailed, daemon.init(argc, argv));
    }
    // 6.
    {
        const uint64_t cycleTime{10000000};
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*mockWatchdogIf, enable).Times(0);
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled()).WillOnce(Return(false));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getCycleTimeInNs()).WillOnce(Return(cycleTime));
        factory::MachineConfigFactory::SupervisionBufferConfig config{};
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig()).WillOnce(ReturnRef(config));

        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(cycleTime, _))
            .WillOnce(Return(-1));
        EXPECT_CALL(*timers::s_mockCycleTimer_p, init(-1)).WillOnce(Return(-3));

        // construct workers passed
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, init()).Times(1).WillOnce(Return(true));
        ara::core::Vector<ara::core::String> mockSwClusterList;
        mockSwClusterList.emplace_back("swcluster");
        ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterResult(mockSwClusterList);
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(getSwClusterResult));
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, constructWorkers).WillOnce(Return(true));

        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kCycleTimeInitFailed, daemon.init(argc, argv));
        logCheck.expectLogs(__LINE__, {{"ERROR", "Phm Daemon", "Initialization", "CycleTimer", "failed"}});
    }
    // 7.
    {
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*mockWatchdogIf, enable).Times(0);
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled()).WillOnce(Return(false));
        factory::MachineConfigFactory::SupervisionBufferConfig config{};
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig()).WillOnce(ReturnRef(config));

        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, init()).Times(1).WillOnce(Return(false));

        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kConstructFlatCfgFactoryFailed, daemon.init(argc, argv));
        logCheck.expectLogs(__LINE__, {});
    }
    // 8.
    {
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, init()).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled()).WillOnce(Return(false));
        factory::MachineConfigFactory::SupervisionBufferConfig config{};
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig()).WillOnce(ReturnRef(config));

        ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterResult =
            ara::core::Result<ara::core::Vector<ara::core::String>>::FromError(ara::core::CoreErrc::kInvalidArgument);
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*mockWatchdogIf, enable).Times(0);

        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(getSwClusterResult));

        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kConstructFlatCfgFactoryFailed, daemon.init(argc, argv));
        logCheck.expectLogs(__LINE__, {{"ERROR", "Phm Daemon", "retrieving", "software cluster", "failed"}});
    }
    // 9.
    {
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled()).WillOnce(Return(false));
        factory::MachineConfigFactory::SupervisionBufferConfig config{};
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig()).WillOnce(ReturnRef(config));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getCycleTimeInNs()).WillOnce(Return(cycleTime));

        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(cycleTime, _))
            .WillOnce(Return(cycleTime));
        EXPECT_CALL(*timers::s_mockCycleTimer_p, init(cycleTime)).WillOnce(Return(cycleTime));
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).WillOnce(Return(accuracy));

        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, init()).Times(1).WillOnce(Return(true));
        ara::core::Vector<ara::core::String> mockSwClusterList;
        ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterResult(mockSwClusterList);
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(getSwClusterResult));

        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(false));

        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kWatchdogInitFailed, daemon.init(argc, argv));
        logCheck.expectLogs(__LINE__, {{"WARN", "Phm Daemon", "starting without any software cluster"},
                                       {"INFO", "Phm Daemon", "periodicity"},
                                       {"DEBUG", "Phm Daemon", "accuracy", "system clock"},
                                       {"ERROR", "Phm Daemon", "Initialization", "watchdog failed"}});
    }
    // 10.
    {
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled()).WillOnce(Return(false));
        factory::MachineConfigFactory::SupervisionBufferConfig config{};
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig()).WillOnce(ReturnRef(config));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getCycleTimeInNs()).WillOnce(Return(cycleTime));

        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(cycleTime, _))
            .WillOnce(Return(cycleTime));
        EXPECT_CALL(*timers::s_mockCycleTimer_p, init(cycleTime)).WillOnce(Return(cycleTime));
        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).WillOnce(Return(accuracy));

        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, init()).Times(1).WillOnce(Return(true));
        ara::core::Vector<ara::core::String> mockSwClusterList;
        ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterResult(mockSwClusterList);
        EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(getSwClusterResult));

        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
        EXPECT_CALL(*mockWatchdogIf, enable).WillOnce(Return(false));

        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kWatchdogEnableFailed, daemon.init(argc, argv));
        logCheck.expectLogs(__LINE__, {{"WARN", "Phm Daemon", "starting without any software cluster"},
                                       {"INFO", "Phm Daemon", "periodicity"},
                                       {"DEBUG", "Phm Daemon", "accuracy", "system clock"},
                                       {"ERROR", "Phm Daemon", "Enabling", "watchdog failed"}});
    }
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`VerifyDaemonInitInCaseOfconstructWorkersFailed`
/// | :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///     1     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 kConstructFlatCfgFactoryFailed
///           | - simulate failure in construction of workers
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, VerifyDaemonInitInCaseOfconstructWorkersFailed)
{
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).Times(0);
    EXPECT_CALL(*mockWatchdogIf, enable).Times(0);

    EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled()).WillOnce(Return(false));
    factory::MachineConfigFactory::SupervisionBufferConfig config{};
    EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig()).WillOnce(ReturnRef(config));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, init()).Times(1).WillOnce(Return(true));
    ara::core::Vector<ara::core::String> mockSwClusterList;
    mockSwClusterList.emplace_back("swClustermock");
    ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterResult(mockSwClusterList);
    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList()).WillOnce(Return(getSwClusterResult));
    EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, constructWorkers).WillOnce(Return(false));

    PhmDaemon daemon{mockOsClock_,
                     bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                     std::move(mockWatchdogIf)};

    char* argv[] = {const_cast<char*>("./filename"), nullptr};
    int argc{1};
    logCheck.capture();
    EXPECT_EQ(PhmDaemon::EInitCode::kConstructFlatCfgFactoryFailed, daemon.init(argc, argv));
    logCheck.expectLogs(__LINE__, {{"ERROR", "Phm Daemon", "failed", "create worker objects"}});
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// | _`VerifyExmInitFailed`
/// | :need:`SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036`
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///     1     | Invoke PhmDaemon::init(1, {"./filename"}) with:                 kConstructFlatCfgFactoryFailed
///           | - simulate failure in Process State Reader
/// ========= ================================================================= ====================================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, VerifyExmInitFailed)
{
    // 1.
    {
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*mockWatchdogIf, enable).Times(0);
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled()).WillOnce(Return(false));
        factory::MachineConfigFactory::SupervisionBufferConfig config{};
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, getSupervisionBufferConfig()).WillOnce(ReturnRef(config));

        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, init()).Times(1).WillOnce(Return(false));

        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        logCheck.capture();
        EXPECT_EQ(PhmDaemon::EInitCode::kConstructFlatCfgFactoryFailed, daemon.init(argc, argv));
        logCheck.expectLogs(__LINE__, {});
    }
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`VerifyCyclicPhaseInvalidClock`
///
/// ========= =================================================== ===============================
/// Test Step Description                                          Expected Result
/// ========= =================================================== ===============================
///   Setup   Prepare initialized daemon
///     1     Simulate failed clock
///     2     Report execution client succcessfully.
///     3     Set OS clock sleep successfully and set next cycle
///     4     invoke the PhmDaemon::startCyclicExec() method      startCyclicExec(): success,
///                                                               performCyclicTriggers(_): 2,
///                                                               UINT64_MAX is set as timestamp
///                                                               for cyclic calculations.
///                                                               Watchdog is disabled.
/// ========= =================================================== ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, VerifyCyclicPhaseInvalidClock)
{
    // Setup
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, disable).Times(1);
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(::testing::AnyNumber());

    auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});

    // 1
    timers::mockReturnValueGetMonotonicSystemClock = 0U;

    // 2
    ara::exec::MockExecutionClient mockExmClient{};
    EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));

    // 3
    EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(42 * 1000 * 1000));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(42 * 1000 * 1000)).Times(1);
    EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(_)).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(Eq(UINT64_MAX)))
        .Times(2)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, performCyclicTriggers(Eq(UINT64_MAX))).Times(2);
    EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, hasRecoveryNotificationTimeout())
        .Times(AnyNumber())
        .WillRepeatedly(Return(false));

    struct timespec ts;
    ts.tv_nsec = 1000000;
    ts.tv_sec = 1;
    EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).WillRepeatedly(ReturnRef(ts));

    MockAtomic mockAtomic{};
    EXPECT_CALL(mockAtomic, load).WillOnce(Return(false)).WillOnce(Return(false)).WillRepeatedly(Return(true));

    // 4
    logCheck.capture();
    EXPECT_EQ(daemon->startCyclicExec(mockExmClient, mockAtomic), true);
    logCheck.expectNoMatch(__LINE__, {{"WARN"}, {"ERROR"}});
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the watchdog disable due to termination request for the PHM daemon**
///
/// | _`VerifyCyclicPhase_AbortSleepIfTerminationSignalReceived`
/// | :need:`SWS_SAF_PHM_DAEMON_DOES_NOT_CALL_WATCHDOG_DISABLE_WHEN_KILLED_00006`
///
/// ========= ================================================ ===============================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================
///   Setup   Prepare initialized daemon
///     1     Report execution client succcessfully.
///     2     Setup sleep() Method to be immediately
///           interrupted
///     3     invoke the PhmDaemon::startCyclicExec() method   startCyclicExec(): success,
///                                                            performCyclicTriggers(_) is
///                                                            called once. Loop exits
///                                                            after first call to sleep.
///                                                            Watchdog is disabled.
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, VerifyCyclicPhase_AbortSleepIfTerminationSignalReceived)
{
    // Setup
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, disable).Times(1);
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(::testing::AnyNumber());
    auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});

    // 1
    ara::exec::MockExecutionClient mockExmClient{};
    EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));

    // 2.1
    MockAtomic mockAtomic{};
    // First check in while condition succeeds, then sleep is interrupted
    EXPECT_CALL(mockAtomic, load).WillOnce(Return(false));
    EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(42 * 1000 * 1000));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(42 * 1000 * 1000)).Times(1);
    struct timespec ts;
    EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).WillOnce(ReturnRef(ts));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, hasRecoveryNotificationTimeout())
        .Times(AnyNumber())
        .WillRepeatedly(Return(false));
    EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, performCyclicTriggers(_)).Times(1);

    // 2.2
    EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(_)).Times(1).WillOnce(Return(EINTR));

    // 3
    logCheck.capture();
    EXPECT_EQ(daemon->startCyclicExec(mockExmClient, mockAtomic), true);
    logCheck.expectLogs(__LINE__, {{"INFO", "Phm Daemon", "Sleep", "interrupted", "termination"},
                                   {"INFO", "Received termination request"}});
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`FiresWatchdogInCaseOfRecoveryActionTimeout`
///
/// | :need:`SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004`
/// | :need:`SWS_PHM_00104`
/// | :need:`SWS_PHM_00105`
/// | :need:`SWS_PHM_00106`
///
/// ========= ================================================ ===============================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================
///   Setup   | Create initialized PhmDaemon object
///           | Configure mock expectations so that a
///           |  * Process State Reader has no failure in
///           | distribution
///           |  * Recovery Notification has a timeout
///           |  * Watchdog is fired
///     1     | Invoke the PhmDaemon::startCyclicExec() method | startCyclicExec() success
///           |                                                | Expectations satisfied:
///           |                                                |  * Watchdog was fired.
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, FiresWatchdogInCaseOfRecoveryActionTimeout)
{
    {
        // Setup
        // Watchdog Expectation
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
        EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*mockWatchdogIf, disable).Times(1);
        EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(0);
        // --> Expect watchdog firing
        EXPECT_CALL(*mockWatchdogIf, fireWatchdogReaction).Times(1);
        auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});
        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(42 * 1000 * 1000));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(42 * 1000 * 1000)).Times(1);
        EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(_)).Times(AnyNumber()).WillRepeatedly(Return(0));
        struct timespec ts;
        EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).Times(AnyNumber()).WillRepeatedly(ReturnRef(ts));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(_)).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, performCyclicTriggers(_)).Times(1);
        // --> Expect that the SwClusterHandler experiences a recovery notification timeout
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, hasRecoveryNotificationTimeout())
            .Times(1)
            .WillOnce(Return(true));
        MockAtomic mockAtomic{};
        EXPECT_CALL(mockAtomic, load).WillOnce(Return(false)).WillOnce(Return(true));

        // 1
        logCheck.capture();
        EXPECT_EQ(daemon->startCyclicExec(successfulExMClient, mockAtomic), true);
        logCheck.expectNoMatch(__LINE__, {{"WARN"}, {"ERROR"}});
    }
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that watchdog is fired in case of process state reader failed**
///
/// | _`FiresWatchdogInCaseOfProcessStateReaderFailed`
/// | :need:`SWS_SAF_PHM_DAEMON_EXM_PROCESS_STATE_ERROR_00037`
///
/// ========= ================================================ ===============================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================
///   Setup   | Create initialized PhmDaemon object
///           | Configure mock expectations so that a
///           |   * Process State Reader has a failure in
///           | distribution
///           |   * Recovery Notification has a timeout
///           |   * Watchdog is fired
///     1     | Invoke the PhmDaemon::startCyclicExec() method | startCyclicExec() success
///           |                                                | Expectations satisfied:
///           |                                                |  * Watchdog was fired.
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, FiresWatchdogInCaseOfProcessStateReaderFailed)
{
    // Setup
    // Watchdog Expectation
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, disable).Times(1);
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(0);
    // --> Expect watchdog firing
    EXPECT_CALL(*mockWatchdogIf, fireWatchdogReaction).Times(1);

    auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});

    EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(42 * 1000 * 1000));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(42 * 1000 * 1000)).Times(1);
    EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(_)).Times(AnyNumber()).WillRepeatedly(Return(0));
    struct timespec ts;
    EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).Times(AnyNumber()).WillRepeatedly(ReturnRef(ts));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(_)).Times(1).WillOnce(Return(false));
    MockAtomic mockAtomic{};
    EXPECT_CALL(mockAtomic, load).WillOnce(Return(false)).WillOnce(Return(true));

    // 1
    logCheck.capture();
    EXPECT_EQ(daemon->startCyclicExec(successfulExMClient, mockAtomic), true);
    logCheck.expectNoMatch(__LINE__, {{"WARN"}, {"ERROR"}});
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`CyclicExecutionInCaseOfTimerStartFailed`
///
/// ========= ================================================ ===============================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================
///   Setup   | Create initialized PhmDaemon object
///           | Configure mock expectations so that a
///           |   * Start timer fails
///     1     | Invoke the PhmDaemon::startCyclicExec() method | startCyclicExec() failed
///           |                                                | Expectations satisfied:
///           |                                                |  * Start timer fails.
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, CyclicExecutionInCaseOfTimerStartFailed)
{
    // Setup
    // Watchdog Expectation
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, disable).Times(0);
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(0);

    auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});

    EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(false));
    MockAtomic mockAtomic{};

    // 1
    logCheck.capture();
    EXPECT_EQ(daemon->startCyclicExec(successfulExMClient, mockAtomic), false);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Phm Daemon", "Failed to get initial timestamp"}});
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`VerifyExmReporting`
///
/// ========= ================================================ ===============================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================
///   Setup   Create mock Watchdog interface
///     1     Create an execution client mock                  | startCyclicExec() success
///           with successful reporting to Exm                 | No errors logged
///     2     Create an execution client mock                  | startCyclicExec() success
///           with unsuccessful reporting to Exm               | Warning is logged
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, VerifyExmReporting)
{
    // Setup
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, disable).Times(2);
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(::testing::AnyNumber());
    ara::exec::MockExecutionClient mockExmClient{};

    auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});

    {
        // 1.
        ara::exec::MockExecutionClient mockExmClient{};

        EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(ara::core::Result<void>()));

        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(42 * 1000 * 1000));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(42 * 1000 * 1000)).Times(1);
        EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(nsOverDeadline)).Times(2).WillRepeatedly(Return(0));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(_)).Times(2).WillRepeatedly(Return(true));
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, performCyclicTriggers(_)).Times(2);
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, hasRecoveryNotificationTimeout())
            .Times(AnyNumber())
            .WillRepeatedly(Return(false));

        struct timespec ts;
        ts.tv_nsec = 1000000;
        ts.tv_sec = 1;
        EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).WillRepeatedly(ReturnRef(ts));

        MockAtomic mockAtomic{};
        EXPECT_CALL(mockAtomic, load).WillOnce(Return(false)).WillOnce(Return(false)).WillRepeatedly(Return(true));

        EXPECT_EQ(daemon->startCyclicExec(mockExmClient, mockAtomic), true);
    }

    {
        // 2.
        ara::exec::MockExecutionClient mockExmClient{};

        EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(ara::core::Result<void>(ara::core::CoreErrc::kInvalidArgument)));

        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(42 * 1000 * 1000));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(42 * 1000 * 1000)).Times(1);
        EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(nsOverDeadline)).Times(2).WillRepeatedly(Return(0));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(_)).Times(2).WillRepeatedly(Return(true));
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, performCyclicTriggers(_)).Times(2);
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, hasRecoveryNotificationTimeout())
            .Times(AnyNumber())
            .WillRepeatedly(Return(false));

        struct timespec ts;
        ts.tv_nsec = 1000000;
        ts.tv_sec = 1;

        EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).WillRepeatedly(ReturnRef(ts));

        MockAtomic mockAtomic{};
        EXPECT_CALL(mockAtomic, load).WillOnce(Return(false)).WillOnce(Return(false)).WillRepeatedly(Return(true));

        logCheck.capture();
        EXPECT_EQ(daemon->startCyclicExec(mockExmClient, mockAtomic), true);
        logCheck.expectLogs(__LINE__, {{"WARN", "Phm Daemon", "Could not report", "kRunning to ExM"}},
                            true /*permissive*/);
    }
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// _`VerifySleepTimer`
///
/// ========= ================================================ ===============================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================
///   Setup   Create mock Watchdog interface
///     1     Create CycleTimer mock which fails               | startCyclicExec() success
///           during sleep()                                   | Error is logged
///     2     Create CycleTimer mock which acting              | startCyclicExec() success
///           like deadline is already over                    | warning is logged
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_UT, VerifySleepTimer)
{
    // Setup
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, disable).Times(2);
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(::testing::AnyNumber());
    ara::exec::MockExecutionClient mockExmClient{};

    auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});
    {
        // 1.
        ara::exec::MockExecutionClient mockExmClient{};

        EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(ara::core::Result<void>()));

        const int sleepErrorCode = 10;
        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(42 * 1000 * 1000));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(42 * 1000 * 1000)).Times(1);
        EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(nsOverDeadline))
            .Times(2)
            .WillOnce(Return(0))
            .WillOnce(Return(sleepErrorCode));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(_)).Times(2).WillRepeatedly(Return(true));
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, performCyclicTriggers(_)).Times(2);
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, hasRecoveryNotificationTimeout())
            .Times(AnyNumber())
            .WillRepeatedly(Return(false));
        struct timespec ts;
        ts.tv_nsec = 1000000;
        ts.tv_sec = 1;

        EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).WillRepeatedly(ReturnRef(ts));
        MockAtomic mockAtomic{};
        EXPECT_CALL(mockAtomic, load).WillOnce(Return(false)).WillOnce(Return(false)).WillRepeatedly(Return(true));

        logCheck.capture();
        EXPECT_EQ(daemon->startCyclicExec(mockExmClient, mockAtomic), true);
        logCheck.expectLogs(__LINE__, {{"ERROR", "Phm Daemon", "Error during sleep"}}, true /*permissive*/);
    }
    {
        // 2.
        ara::exec::MockExecutionClient mockExmClient{};
        EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(ara::core::Result<void>()));

        std::uint64_t oneMsInNs = 1000000;
        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(oneMsInNs));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeExmActivation(oneMsInNs)).Times(1);
        EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(nsOverDeadline))
            .Times(1)
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(oneMsInNs),
                                       Return(timers::CycleTimer::kDeadlineAlreadyOver)));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(_)).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, performCyclicTriggers(_)).Times(1);
        EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, hasRecoveryNotificationTimeout())
            .Times(AnyNumber())
            .WillRepeatedly(Return(false));
        struct timespec ts;
        ts.tv_nsec = 1000000;
        ts.tv_sec = 1;

        EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).WillRepeatedly(ReturnRef(ts));
        MockAtomic mockAtomic{};
        EXPECT_CALL(mockAtomic, load).WillOnce(Return(false)).WillRepeatedly(Return(true));

        logCheck.capture();
        EXPECT_EQ(daemon->startCyclicExec(mockExmClient, mockAtomic), true);
        logCheck.expectLogs(__LINE__, {{"WARN", "took 1 ms longer than the configured cycle time"}},
                            true /*permissive*/);
    }
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    delete common::s_mockPhmSignalHandler_p;
    delete daemon::s_mockSwClusterHandler_p;
    delete factory::s_mockMachineConfigFactory_p;
    delete ifexm::s_mockProcessStateReader_p;
    delete timers::s_mockCycleTimer_p;
    delete timers::s_mockCycleTimeValidator_p;
    delete timers::s_stubOsClockInterface_p;

    return result;
}

//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "MockCycleTimeValidator.hpp"
#include "MockCycleTimer.hpp"
#include "MockExecutionClient.hpp"
#include "MockIProcessDataBaseClient.hpp"
#include "MockIProcessStateClient.hpp"
#include "MockISafetyLogger.hpp"
#include "MockLogical.hpp"
#include "MockMachineConfigFactory.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockPhmSignalHandler.hpp"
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

/// @brief Unit Test of PhmDaemon class
///
/// @page PhmDaemonUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PhmDaemon Unit Test
///      :id: TS_CLASS_PHM-DAEMON
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_DAEMON
///
///      **Test Scope**
///
///          This unit test case is to verify the creation, deletion and usage of PhmDaemon objects.
///
///      **Test Design**
///
///          Google test with mocked interfaces for PhmDaemon class.
///
///      **Test cases**
///
///      .. doxygenpage:: PhmDaemonTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class PhmDaemon_Fixture : public ::testing::Test
{
public:
    PhmDaemon_Fixture()
    {
    }

    void SetUp()
    {
        mockFlatCfgPtr = new MockFlatCfg();

        // successfulExmClient always succeeds reporting
        ON_CALL(successfulExMClient, ReportExecutionState(_)).WillByDefault(Return(ara::core::Result<void>()));

        timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;
    }

    void TearDown()
    {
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
            EXPECT_CALL(*daemon::s_mockPhmSignalHandler_p, registerHandler()).WillOnce(Return(true));
        }
        else
        {
            EXPECT_CALL(*daemon::s_mockPhmSignalHandler_p, registerHandler()).Times(0);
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
        logCheck.expectLogs(
            __LINE__, {{"INFO", "Phm Daemon", "periodicity"}, {"DEBUG", "Phm Daemon", "accuracy", "system clock"}});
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
/// **Test case: Verify the specified behavior of the initialization phase of the daemon**
///
/// ========= ================================================================= ====================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= ====================================
///     1     Scenario: positive case, init success with termination enabled    cycleTime:20000000 accuracy:1000000
///                                                                             Signal handler registered
///     2     Scenario: positive case, init success with termination disabled   cycleTime:20000000 accuracy:1000000
///                                                                             No Signal handler registered
///           Invoke the PhmDaemon::init(1, {"./filename"}) method              kNoError
///     3     Scenario: init failure: cmdline args                              cycletimers not invoked
///           Invoke the PhmDaemon::init(2, {"./filename", "-v"}) method        kPrintHelpOrVersion
///     4     Scenario: init failure: cmdline args                              cycletimers not invoked
///           Invoke the PhmDaemon::init(2, {"./filename", "-h"}) method        kPrintHelpOrVersion
///     5     Scenario: init failure: cmdline args                              cycletimers not invoked
///           Invoke the PhmDaemon::init(2, {"./filename", "-k"}) method        kParsingError
///     6     Scenario: init failure: init of MachineConfigFactory failed       machineConfigFactory.init failure
///           Invoke the PhmDaemon::init(1, {"./filename"}) method              kMachineConfigInitFailed
///     7     Scenario: init failure: register signal handler failed            registerHandler failure
///           Invoke the PhmDaemon::init(1, {"./filename"}) method              kSignalHandlerRegistrationFailed
///     8     Scenario: init failure: cycletimer                                cycleTimer.init failure
///           Invoke the PhmDaemon::init(1, {"./filename"}) method              kCycleTimeInitFailed
///     9     Scenario: Failed initialization in Process State Reader           Process State Reader failed
///           Invoke the PhmDaemon::init(1, {"./filename"}) method              kConstructFlatCfgFactoryFailed
///    10     Scenario: construct workers failure                               constructWorkers failure
///           Invoke the PhmDaemon::init(1, {"./filename"}) method              kConstructFlatCfgFactoryFailed
///    11     Scenario: construct with invalid SwClusterList                    invalid SwClusterList
///           Invoke the PhmDaemon::init(1, {"./filename"}) method              kConstructFlatCfgFactoryFailed
///    12     Scenario: watchdog init failed                                    watchdog init failure
///           Invoke the PhmDaemon::init(1, {"./filename"}) method              kWatchdogInitFailed
///    13     Scenario: watchdog enable failed                                  watchdog enable failure
///           Invoke the PhmDaemon::init(1, {"./filename"}) method              kWatchdogEnableFailed
/// ========= ================================================================= ====================================

///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_Fixture, VerifyInitPhase)
{
    // 1. Scenario: positive case, init success with termination enabled
    {
        const bool isTerminationEnabled = true;
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
        EXPECT_CALL(*mockWatchdogIf, enable).WillOnce(Return(true));

        ara::core::Vector<ara::core::String> noSwClusters = {};
        createInitializedDaemon(std::move(mockWatchdogIf), noSwClusters, isTerminationEnabled);
    }
    // 2. Scenario: positive case, init success with termination disabled
    {
        const bool isTerminationEnabled = false;
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
        EXPECT_CALL(*mockWatchdogIf, enable).WillOnce(Return(true));

        ara::core::Vector<ara::core::String> noSwClusters = {};
        createInitializedDaemon(std::move(mockWatchdogIf), noSwClusters, isTerminationEnabled);
    }
    // 3. Scenario: init failure: cmdline args "-v"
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
    // 4. Scenario: init failure: cmdline args "-h"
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
    // 5. Scenario: init failure: invalid cmdline args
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
    // 6. Scenario: init failure: init of MachineConfigFactory failed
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
    // 7. Scenario: init failure: register signal handler failed
    {
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).Times(0);
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, init()).WillOnce(Return(true));
        EXPECT_CALL(*factory::s_mockMachineConfigFactory_p, isPhmShutdownEnabled()).WillOnce(Return(true));
        EXPECT_CALL(*daemon::s_mockPhmSignalHandler_p, registerHandler()).WillOnce(Return(false));

        PhmDaemon daemon{mockOsClock_,
                         bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::factory),
                         std::move(mockWatchdogIf)};

        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        int argc{1};
        EXPECT_EQ(PhmDaemon::EInitCode::kSignalHandlerRegistrationFailed, daemon.init(argc, argv));
    }
    // 8. Scenario: init failure: cycletimer init failure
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
    // 9. Scenario: Failed initialization in Process State Reader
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
    // 10. Scenario: construct workers failure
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
        logCheck.expectLogs(__LINE__, {{"ERROR", "PHM Daemon", "failed", "create worker objects"}});
    }
    // 11. Scenario: construct with invalid SwClusterList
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
        logCheck.expectLogs(__LINE__, {{"ERROR", "PHM Daemon", "retrieving", "software cluster", "failed"}});
    }
    // 12. Scenario: watchdog init failed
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
        logCheck.expectLogs(__LINE__, {{"INFO", "Phm Daemon", "periodicity"},
                                       {"DEBUG", "Phm Daemon", "accuracy", "system clock"},
                                       {"ERROR", "Phm Daemon", "Initialization", "watchdog failed"}});
    }
    // 13. Scenario: watchdog enable failed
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
        logCheck.expectLogs(__LINE__, {{"INFO", "Phm Daemon", "periodicity"},
                                       {"DEBUG", "Phm Daemon", "accuracy", "system clock"},
                                       {"ERROR", "Phm Daemon", "Enabling", "watchdog failed"}});
    }
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify cyclic execution**
///
/// ========= ================================================ ===============================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================
///   Setup   Create mock Watchdog interface
///     1     Create an execution client mock
///           with successful reporting to Exm                 No errors logged
///     2     Create an execution client mock
///           with unsuccessful reporting to Exm               Warning is logged
///     3     Create CycleTimer mock which fails               Error is logged,
///           to get initial timestamp                         cyclic execution stops
///     4     Create CycleTimer mock which fails               Error is logged,
///           during sleep()                                   cyclic execution continues
///     5     Create CycleTimer mock which acting
///           like deadline is already over                    warning is logged
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_Fixture, VerifyCyclicPhase)
{
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, disable).Times(4);
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(::testing::AnyNumber());
    ara::exec::MockExecutionClient mockExmClient{};

    auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});

    {
        // Scenario 1: Simulate successful report to Exm
        ara::exec::MockExecutionClient mockExmClient{};

        EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(ara::core::Result<void>()));

        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(true));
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

        daemon->cyclic(mockExmClient, mockAtomic);
    }

    {
        // Scenario 2: Simulate failing report to Exm
        ara::exec::MockExecutionClient mockExmClient{};

        EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(ara::core::Result<void>(ara::core::CoreErrc::kInvalidArgument)));

        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(true));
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
        daemon->cyclic(mockExmClient, mockAtomic);
        logCheck.expectLogs(__LINE__, {{"WARN", "Phm Daemon", "Could not report", "kRunning to ExM"}});
    }

    {
        // Scenario 3: Failed to get initial timestamp
        ara::exec::MockExecutionClient mockExmClient{};
        EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(ara::core::Result<void>()));

        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(false));

        MockAtomic mockAtomic{};

        logCheck.capture();
        daemon->cyclic(mockExmClient, mockAtomic);
        logCheck.expectLogs(__LINE__, {{"ERROR", "Failed to get initial timestamp"}});
    }

    {
        // Scenario 4: Sleep return value other than 0
        ara::exec::MockExecutionClient mockExmClient{};

        EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(ara::core::Result<void>()));

        const int sleepErrorCode = 10;
        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(true));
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
        daemon->cyclic(mockExmClient, mockAtomic);
        logCheck.expectLogs(__LINE__, {{"ERROR", "Phm Daemon", "Error during sleep"}});
    }
    {
        // Scenario 5: Warning if cycle time is longer than configured
        ara::exec::MockExecutionClient mockExmClient{};
        EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
            .WillOnce(Return(ara::core::Result<void>()));

        std::uint64_t oneMsInNs = 1000000;
        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(true));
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
        daemon->cyclic(mockExmClient, mockAtomic);
        logCheck.expectLogs(__LINE__, {{"WARN", "took 1 ms longer than the configured cycle time"}});
    }
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify cyclic loop for invalid clock**
///
/// ========= ================================================ ===============================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================
///     1     Create an execution client mock                  ReportExecutionState(), success
///     2     Set OS clock sleep and next cycle                clock sleep(): 0
///     3     invoke the PhmDaemon::cyclic() method            performCyclicTriggers(_) : 2
///     4     Simulate failed clock                            UINT64_MAX is set as timestamp
///                                                            for cyclic calculations
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_Fixture, VerifyCyclicPhaseInvalidClock)
{
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, disable).Times(1);
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(::testing::AnyNumber());

    auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});

    ara::exec::MockExecutionClient mockExmClient{};

    // Simulate failed clock
    timers::mockReturnValueGetMonotonicSystemClock = 0U;

    EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));

    EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(true));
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

    logCheck.capture();
    daemon->cyclic(mockExmClient, mockAtomic);
    logCheck.expectLogs(__LINE__, {});
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the specified behavior of the cyclic phase for the PHM daemon**
///
/// ========= ================================================ ===============================
/// Test Step Description                                      Expected Result
/// ========= ================================================ ===============================
///     1     Create mocks
///     2     Setup sleep() Method to be immediately
///           interrupted                                      clock sleep(): EINTR
///     3     invoke the PhmDaemon::cyclic() method            performCyclicTriggers(_) is
///                                                            called once. Loop exits
///                                                            after first call to sleep
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_Fixture, VerifyCyclicPhase_AbortSleepIfTerminationSignalReceived)
{
    // 1
    std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
    EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, disable).Times(1);
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(::testing::AnyNumber());
    ara::exec::MockExecutionClient mockExmClient{};
    // Simulate successful report to Exm
    EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillOnce(Return(ara::core::Result<void>()));
    auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});

    MockAtomic mockAtomic{};
    // First check in while condition succeeds, then sleep is interrupted
    EXPECT_CALL(mockAtomic, load).WillOnce(Return(false));
    EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, hasRecoveryNotificationTimeout())
        .Times(AnyNumber())
        .WillRepeatedly(Return(false));
    EXPECT_CALL(*daemon::s_mockSwClusterHandler_p, performCyclicTriggers(_)).Times(1);

    // 2
    EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(_)).Times(1).WillOnce(Return(EINTR));

    // 3
    logCheck.capture();
    daemon->cyclic(mockExmClient, mockAtomic);
    logCheck.expectLogs(__LINE__, {{"INFO", "Phm Daemon", "Sleep", "interrupted", "termination"}});
}

/// @page PhmDaemonTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that watchdog is fired in case of recovery notification timeout**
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
///     1     | Invoke the PhmDaemon::cyclic() method          | Expectations satisfied:
///           |                                                |  * Watchdog was fired.
///   Setup   | Create initialized PhmDaemon object
///           | Configure mock expectations so that a
///           |   * Process State Reader has a failure in
///           | distribution
///           |   * Recovery Notification has a timeout
///           |   * Watchdog is fired
///     2     | Invoke the PhmDaemon::cyclic() method          | Expectations satisfied:
///           |                                                |  * Watchdog was fired.
/// ========= ================================================ ===============================
///
/// @endverbatim
/// @}
TEST_F(PhmDaemon_Fixture, FiresWatchdogInCaseOfRecoveryActionTimeout)
{
    // 1
    {
        // Watchdog Expectation
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
        EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockWatchdogIf, disable).Times(1);
        // --> Expect watchdog firing
        EXPECT_CALL(*mockWatchdogIf, fireWatchdogReaction).Times(1);
        auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});
        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(true));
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

        logCheck.capture();
        daemon->cyclic(successfulExMClient, mockAtomic);
        logCheck.expectLogs(__LINE__, {});
    }
    // 2
    {
        // Watchdog Expectation
        std::unique_ptr<MockWatchdogIf> mockWatchdogIf{std::make_unique<MockWatchdogIf>()};
        EXPECT_CALL(*mockWatchdogIf, init).WillOnce(Return(true));
        EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockWatchdogIf, disable).Times(1);
        // --> Expect watchdog firing
        EXPECT_CALL(*mockWatchdogIf, fireWatchdogReaction).Times(1);
        auto daemon = createInitializedDaemon(std::move(mockWatchdogIf), {"swc_x"});
        EXPECT_CALL(*timers::s_mockCycleTimer_p, start()).Times(1).WillOnce(Return(true));
        EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(_)).Times(AnyNumber()).WillRepeatedly(Return(0));
        struct timespec ts;
        EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).Times(AnyNumber()).WillRepeatedly(ReturnRef(ts));
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, distributeChanges(_)).Times(1).WillOnce(Return(false));
        MockAtomic mockAtomic{};
        EXPECT_CALL(mockAtomic, load).WillOnce(Return(false)).WillOnce(Return(true));

        logCheck.capture();
        daemon->cyclic(successfulExMClient, mockAtomic);
        logCheck.expectLogs(__LINE__, {});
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

    delete timers::s_mockCycleTimer_p;
    delete ifexm::s_mockProcessStateReader_p;
    delete daemon::s_mockSwClusterHandler_p;
    delete timers::s_mockCycleTimeValidator_p;
    delete timers::s_stubOsClockInterface_p;
    delete factory::s_mockMachineConfigFactory_p;
    delete daemon::s_mockPhmSignalHandler_p;
    return result;
}

//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <unistd.h>

#include <csignal>
#include <iostream>
#include <vector>

// Stub needs to be included before other ara::log mocks
#include "LogStreamToCout.h"
#include "LoggingMock.h"
#include "MockCycleTimeValidator.hpp"
#include "MockCycleTimer.hpp"
#include "MockExecutionClient.hpp"
#include "MockNotification.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLogger.hpp"
#include "MockTimeConversion.hpp"
#include "MockWatchdogIf.hpp"
#include "bosch/vrte/saf/daemon/PhmDaemon.hpp"
#include "bosch/vrte/saf/daemon/SwClusterHandler.hpp"
#include "bosch/vrte/saf/factory/FlatCfgFactory.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfAppl.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/ipc/Ipc_SharedMemory.hpp"
#include "bosch/vrte/saf/recovery/Notification.hpp"
#include "bosch/vrte/saf/supervision/Global.hpp"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "bosch/vrte/saf/supervision/Local.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gtest/gtest.h"
#include "posix/MockOsClockInterface.hpp"

using namespace bosch::vrte::saf;
using namespace bosch::vrte::saf::ifappl;
using namespace bosch::vrte::saf::ipc;

using ::testing::_;
using ::testing::An;
using ::testing::AnyNumber;
using ::testing::AtLeast;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::HasSubstr;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::ReturnRef;

namespace tests
{
namespace componenttests
{

/// @brief Daemon Component Test
///
/// @page DaemonCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Daemon_SCT
///      :id: TS_COMPONENT_DAEMON
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_DAEMON,
///         DD_DEADLINE_CONFIG_LOAD
///
///      **Test Scope**
///
///          This component test is focusing on Daemon component.
///          The construction of PHMDaemon, SwClusterHandler, Factory objects
///          and subsequent cyclic evaluation is tested.
///
///          - :ref:`seq-construct-workers`.
///          - :ref:`seq-daemon-parse-arguments`.
///          - :ref:`seq-daemon-cyclic-triggers`.
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///             - Daemon
///             - Factory
///             - Interface Application (ifappl)
///             - Inter process communication (ipc)
///             - Supervision
///
///          For the other software components - notification, timers, corresponding mocks are used to simulate
///          the initialization of the phm daemon and recovery notification. The Execution client
///          interface is also mocked for this component test to simulate report of krunning.
///
///          The daemon test component reuses the following test configuration SW Cluster from Factory_FlatCfg_SCT
///
///             - "CT_InterfaceSupervisionRecovery"
///
///          .. warning::
///
///             Due to the current test limitation  (focus on swcluster handler) the following design decisions
///             are not part of validation.
///
///                 - DD_DAEMON_MAX_CYCLE_TIME
///                 - DD_DAEMON_TIMER_INIT
///                 - DD_DAEMON_ABS_TIMER
///                 - DD_DAEMON_MONOTONIC
///                 - DD_DAEMON_SWC_COMPOSITION
///                 - DD_DAEMON_INVALID_CONF
///                 - DD_DAEMON_SW_SEPARATION
///
///      **Test cases**
///
///      .. doxygenpage:: DaemonCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class Daemon_SCT : public ::testing::Test
{
public:
    Daemon_SCT()
    {
    }

    void SetUp()
    {
    }
    void TearDown()
    {
    }

protected:
    MockOsClockInterface mockOsClock_{};
    std::unique_ptr<bosch::vrte::saf::watchdog::MockWatchdogIf> mockWatchdogIf{
        std::make_unique<bosch::vrte::saf::watchdog::MockWatchdogIf>()};

    test::LogCheck logCheck;
};

MATCHER_P(HasSubstrCheck, subStr, "")
{
    std::vector<char> input(arg.begin(), arg.end());
    std::string logMessage(input.begin(), input.end());
    Matcher<std::string> m = HasSubstr(subStr);
    return m.Matches(logMessage);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the creation of factory objects and cyclic trigger for supervision evaluation**
/// Refer to VRTE_SCT\/factory\/flatcfg\/model\/ configurations
///
/// ========= =============================== ==========================================================================
/// Test Step Description                                          Expected objects
/// ========= =============================== ==========================================================================
///     1     | Construction of               | phmDaemonInstance object is constructed.
///           | phmdaemon worker object       | phmClusterHandler object for CT_InterfaceSupervisionRecovery is
///           | 1.a. Call the PhmDaemon       | constructed.
///           | init function                 |
///     2     | Construct the factory worker  |
///           | objects using swcluster       |
///           | handler                       | Log messages are obtained as expected
///           |  2.a  Machine Configuration   |   No PHM Machine Configuration found
///           |                               |   Using default configuration
///           |  2.b. Process States          |   Successfully created Process States
///           |                               |   Number of constructed Process States
///           |  2.c. Shared Memory           |   Successfully created supervised entity interface IPC
///           |                               |   Number of constructed supervised entity interface IPCs
///           |  2.d. Supervised entity       |   Successfully created SupervisedEntityInterface
///           |  interface                    |   Number of constructed supervised entity interfaces
///           |  2.e. Supervision             |   Successfully created supervision checkpoint
///           |  checkpoints                  |   Number of constructed supervision checkpoints
///           |  2.f. Alive Supervisions      |   Successfully created alive supervision
///           |                               |   Number of constructed alive supervisions
///           |  2.g. Logical Supervisions    |   Successfully created logical supervision
///           |                               |   Number of constructed logical supervisions
///           |  2.h. Deadline supervision    |   Successfully created deadline supervision
///           |                               |   Number of constructed supervision checkpoints
///           |  2.i. Local supervision       |   Successfully created local supervision
///           |                               |   Number of constructed local supervisions
///           |  2.j. Global supervision      |   Successfully created global supervision
///           |                               |   Number of constructed global supervisions
///           |  2.k.Recovery Notification    |   Successfully created recovery
///           |                               |   Successfully registered recovery
///           |                               |   Number of constructed recovery notifications
///     3     | Evaluate the supervision      |
///           | status                        |
///           |  3.a.  Two source checkpoints |   ReportCheckpoint=true
///           |  are reported                 |   ReportCheckpoint=true
///           | Trigger for cyclic evaluation |
///           |  3.b. send Notification       |   send() is invoked
///           |  3.c. RecoveryNotification    |   cyclictrigger() is invoked
///           |  3.d. RecoveryNotification    |   isFinalTimeoutStateReached() is invoked
/// ========= =============================== ==========================================================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, DefaultDaemonConstructionTest)
{
    // 1. Construct the PhmDaemon object
    EXPECT_CALL(*mockWatchdogIf, init).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, enable).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockWatchdogIf, serviceWatchdog).Times(::testing::AnyNumber());
    EXPECT_CALL(*mockWatchdogIf, disable).Times(1);
    daemon::PhmDaemon phmDaemonInstance{
        mockOsClock_, bosch::vrte::saf::logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision),
        std::move(mockWatchdogIf)};

    // 1.a. Expect messages for PhmDaemon Init functionality
    const uint64_t cycleTime{10000000};
    const uint64_t accuracy{1000000};
    timers::mockReturnValueGetMonotonicSystemClock = 10;
    timers::mockIncrementOffsetGetMonotonicSystemClock = 10;
    EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(cycleTime, _))
        .WillOnce(Return(cycleTime));
    EXPECT_CALL(*timers::s_mockCycleTimer_p, init(cycleTime)).WillOnce(Return(cycleTime));
    EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_)).WillOnce(Return(accuracy));
    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertMilliSecToNanoSec(_))
        .Times(AnyNumber())
        .WillRepeatedly(Return(0));
    EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).Times(AnyNumber()).WillRepeatedly(Return(true));

    int count = 1;
    char value[] = {'r', 'b', '-', 'p', 'h', 'm', 'd'};
    char* val_p = value;
    char** values_dp = &val_p;

    logCheck.capture();
    phmDaemonInstance.init(count, values_dp);
    logCheck.expectLogs(__LINE__,
                        {{"INFO", "No PHM Machine Configuration found", "Using default configuration"},
                         {"DEBUG", "Successfully created Process States"},
                         {"INFO", "Number of constructed Process States", "5"},
                         {"DEBUG", "Successfully created supervised entity interface IPC"},
                         {"INFO", "Number of constructed supervised entity interface IPCs", "10"},
                         {"DEBUG", "Successfully created SupervisedEntityInterface"},
                         {"INFO", "Number of constructed supervised entity interfaces", "10"},
                         {"DEBUG", "Successfully created supervision checkpoint"},
                         {"INFO", "Number of constructed supervision checkpoints", "22"},
                         {"DEBUG", "Successfully created alive supervision"},
                         {"INFO", "Number of constructed alive supervisions", "3"},
                         {"DEBUG", "Successfully created logical supervision"},
                         {"INFO", "Number of constructed logical supervisions", "3"},
                         {"DEBUG", "Successfully created deadline supervision"},
                         {"INFO", "Number of constructed deadline supervisions", "14"},
                         {"DEBUG", "Successfully created local supervision"},
                         {"INFO", "Number of constructed local supervisions", "10"},
                         {"DEBUG", "Successfully created global supervision"},
                         {"INFO", "Number of constructed global supervisions", "6"},
                         {"DEBUG", "created dummy recovery notification"},
                         {"DEBUG", "Successfully created recovery"},
                         {"INFO", "Number of constructed recovery notifications", "4"}},
                        true /*permissive*/);

    // 3. evaluate the supervision status using PhmDaemon cyclic functionality

    // Mock call to ExM
    ara::exec::MockExecutionClient mockExmClient{};
    EXPECT_CALL(mockExmClient, ReportExecutionState(ara::exec::ExecutionState::kRunning))
        .WillRepeatedly(Return(ara::core::Result<void>()));

    EXPECT_CALL(*timers::s_mockCycleTimer_p, start).Times(1).WillOnce(Return(true));

    bosch::vrte::saf::timers::MockAtomic mockAtomic{};
    EXPECT_CALL(mockAtomic, load).Times(2).WillOnce(Return(false)).WillOnce(Return(true));

    std::uint64_t nsAfterDeadline = 0;
    EXPECT_CALL(*timers::s_mockCycleTimer_p, sleep(nsAfterDeadline)).Times(1).WillRepeatedly(Return(0));

    struct timespec ts;
    ts.tv_nsec = 1000000;
    ts.tv_sec = 1;
    EXPECT_CALL(*timers::s_mockCycleTimer_p, calcNextShot()).WillRepeatedly(ReturnRef(ts));

    SupervisedEntityHeader* s_sharedData_p;
    SharedMemory sharedMemory("/phm_phm_se5ConsecutiveSrcError_379990708_Prototype0", sizeof(SupervisedEntityHeader));

    bool resultOfCheckpointReport = false;

    if (sharedMemory.connectReadWrite())
    {
        s_sharedData_p = static_cast<SupervisedEntityHeader*>(sharedMemory.getPointer());
        SupervisedEntityIfAppl someSupervisedEntity(s_sharedData_p);

        // 3.a. Error scenario : Two source checkpoints are reported for a given deadline supervision
        resultOfCheckpointReport = someSupervisedEntity.reportCheckpoint(0U);
        ASSERT_EQ(resultOfCheckpointReport, true);
        resultOfCheckpointReport = someSupervisedEntity.reportCheckpoint(0U);
        ASSERT_EQ(resultOfCheckpointReport, true);

        // 3.b. Expect send of notification
        EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(3);

        // 3.c. Expect recovery notification cyclictriggers
        EXPECT_CALL(*recovery::s_mockNotification_p, cyclicTrigger).Times(4);

        // 3.d. Expect recovery notification timeout check
        EXPECT_CALL(*recovery::s_mockNotification_p, isFinalTimeoutStateReached())
            .Times(4)
            .WillRepeatedly(Return(false));

        phmDaemonInstance.cyclic(mockExmClient, mockAtomic);
    }
    else
    {
        std::cout << "Application: Connection to shared memory failed" << std::endl;
    }
    (void)sharedMemory.destroy();
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    delete recovery::s_mockNotification_p;
    delete timers::s_mockCycleTimeValidator_p;
    delete timers::s_mockCycleTimer_p;
    delete timers::s_mockTimeConversion_p;

    return result;
}

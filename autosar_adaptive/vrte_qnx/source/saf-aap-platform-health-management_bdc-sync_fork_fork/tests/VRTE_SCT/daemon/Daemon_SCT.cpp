//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <sys/ioctl.h>
#include <unistd.h>

#include <csignal>
#include <iostream>
#include <vector>

// Stub needs to be included before other ara::log mocks
#include "LogStreamToCout.h"
#include "LoggingMock.h"
#include "MockCycleTimeValidator.hpp"
#include "MockDeviceIf.hpp"
#include "MockInitialization.h"
#include "MockNotification.hpp"
#include "MockPhmLogger.hpp"
#include "MockPhmSignalHandler.hpp"
#include "bosch/vrte/saf/daemon/SwClusterHandler.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "bosch/vrte/saf/watchdog/Watchdog.hpp"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"
#include "posix/MockTimeLibrary.h"

extern int rb_phmd_main(int argc, char** argv);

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

// clang-format off
/// @brief Daemon Component Test
///
/// @page DaemonCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Daemon_SCT
///      :id: TS_CT_DAEMON
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_DAEMON,
///         DD_DEADLINE_CONFIG_LOAD
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_fault_inj,
///         no_test_SWS_SAF_DAEMON_POST_BUILD_CONFIG_CYCLE_TIME_00002,
///         no_test_SWS_SAF_SINGLE_INSTANCE_PHM_DAEMON_00003, 
///         no_test_SWS_SAF_PHM_SHUTDOWN_00026, 
///         no_test_SWS_SAF_PHM_CONFIGURABLE_SUPERVISED_ENTITY_BUFFER_00032, 
///         no_test_SWS_SAF_PHM_DAEMON_FLATBUFFER_COMPATIBILITY_CHECK_SWCL_00033, 
///         no_test_SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036, 
///         no_test_SWS_SAF_PHM_DAEMON_EXM_PROCESS_STATE_ERROR_00037,
///         no_test_SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038,
///         no_test_SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042,
///         no_test_SWS_SAF_WATCHDOG_REACTION_UNAVAILABLE_RECOVERY_HANDLER_00004,
///         no_test_SWS_SAF_WATCHDOG_DEVICE_ENABLE_00018,
///         test_SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005,
///         no_test_SWS_SAF_PHM_DAEMON_DOES_NOT_CALL_WATCHDOG_DISABLE_WHEN_KILLED_00006,
///         test_SWS_SAF_SUPPORT_NO_WATCHDOG_00010,
///         test_SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016,
///         no_test_SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_QNX_00021,
///         no_test_SWS_SAF_PHM_LOGS_WATCHDOG_REMAINING_TIME_LINUX_00021,
///         no_test_SWS_PHM_00104,
///         no_test_SWS_PHM_00106,
///         no_test_SWS_PHM_00105
///
///      **Test Scope**
///
///          This component test is testing the integration of the :need:`SC_BOSCH_VRTE_SAF_DAEMON` component
///          The following dynamic behavior is verified on component level:
///
///          - :ref:`seq-daemon-init`.
///          - :ref:`seq-daemon-parse-arguments`.
///          - :ref:`seq-construct-workers`.
///          - :ref:`seq-daemon-cyclic-triggers`.
///
///      **Test Design**
///
///          The following software components are used without modification of the integration:
///
///             - Package - core-types (containers)
///             - Package - exm-executionclient-lib
///             - Common (except PhmSignalHandler)
///             - Daemon
///             - Factory
///             - Interface Application (ifappl)
///             - Interface Execution Management (ifexm)
///             - Inter process communication (ipc)
///             - Supervision
///             - Watchdog
///             - Timers (except CycleTimeValidator)
///
///          The following software components are mocked in order to gain test control/fault injection possibilities:
///          
///             - Package - core-types: de/initialize (fault injection)
///             - Common: PhmSignalHandler (fault injection)
///             - Timers: CycleTimeValidator (fault injection)
///             - Recovery (fault injection)
///
///      **Test Method Rationales**
///
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | main() phase                  | Test Method     | Details                                    | Test case reference                                                              |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | | Initialization              | Equivalence,    | | - Invalid                                | | Binary test: :need:`TS_BINARY_DAEMON_STARTUP_REQUEST`                          |
///        | | - startup request           | Fault Injection,| | - Print help request                     | | Binary test: :need:`TS_BINARY_DAEMON_STARTUP_REQUEST`                          |
///        |                               | Interface       | | - Print version request                  | | Binary test: :need:`TS_BINARY_DAEMON_STARTUP_REQUEST`                          |
///        |                               |                 | | - Normal startup request (no argument)   | | `LoadSingleSoftwareCluster`_                                                   |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | | Initialization              | Equivalence,    | | - Error: Ignore terminate signals        | | `IgnoreTerminateSignalsFails`_                                                 |
///        | | - Normal startup request    | Fault Injection,| | - Error: ara core initialize             | | `AraCoreInitializeFails`_                                                      |
///        |                               | Interface,      | | - Load PHM machine config                | |                                                                                |
///        |                               | Boundary        | |   - Success: No config (default values)  | | `LoadSingleSoftwareCluster`_                                                   |
///        |                               |                 | |   - Success: 1 machine config            | | `InitializeSingleWatchdog`_                                                    |
///        |                               |                 | |   - Error: Multiple configs              | | `ErrorMultipleMachineConfigs`_                                                 |
///        |                               |                 | | - Support shutdown (sigterm)             | |                                                                                |
///        |                               |                 | |   - disabled (default)                   | | `LoadSingleSoftwareCluster`_                                                   |
///        |                               |                 | |   - Success: Enable shutdown support     | | `InitializeSingleWatchdog`_                                                    |
///        |                               |                 | |   - Error: Enable shutdown support       | | `EnableShutdownSupportFails`_                                                  |
///        |                               |                 | | - Error: Factory (init)                  | | Binary test: :need:`TS_BINARY_DAEMON_SWCL_FLATBUFFER_COMPATIBILITY`            |
///        |                               |                 | | - Error: Factory (construct: proxy init) | | `ProxyInitializeFails`_                                                        |
///        |                               |                 | | - Success: Factory                       | |                                                                                |
///        |                               |                 | |  - No software cluster (Min: 0)          | | `NoSoftwareCluster`_                                                           |
///        |                               |                 | |  - Single software cluster               | | `LoadSingleSoftwareCluster`_                                                   |
///        |                               |                 | |  - Multiple software cluster (Max: 20)   | | `LoadMultipleSoftwareCluster`_ (Max is based upon processes 20x10=200)         |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | | Initialization              | Equivalence,    | | - Error: CycleTimer initialization       | | `CycleTimerInitializeFails`_                                                   |
///        | | - Normal startup request    | Fault Injection,| | - Error: Watchdog initialization         | | `WatchdogInitializeFails`_                                                     |
///        | | - Success: Factory          | Interface,      | | - Error: Exception                       | | `ExceptionDuringInitialization`_                                               |
///        |                               | Boundary        | | - Success: Watchdog initialization       | |                                                                                |
///        |                               |                 | |   - No watchdog configured               | | `LoadSingleSoftwareCluster`_                                                   |
///        |                               |                 | |   - 1 watchdog configured                | |                                                                                |
///        |                               |                 | |     - Success: Enable                    | | `InitializeSingleWatchdog`_                                                    |
///        |                               |                 | |     - Error: Watchdog enable             | | `SingleWatchdogEnableFails`_                                                   |
///        |                               |                 | |   - Multiple watchdogs configured (10)   | | (No hard limit, watchdog per core is assumed, 10 is >2x of reference HW)       |
///        |                               |                 | |     - Success: Enable minimum boundary   | | `InitializeMultipleWatchdogs`_                                                 |
///        |                               |                 | |     - Success: Enable mid values         | | `InitializeMultipleWatchdogs`_                                                 |
///        |                               |                 | |     - Success: Enable maximum boundary   | | `InitializeMultipleWatchdogs`_                                                 |
///        |                               |                 | |     - Error: Watchdog enable             | | `MultipleWatchdogsOneEnableFails`_                                             |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | Cyclic execution              | Equivalence,    | | Start cyclic execution                   | |                                                                                |
///        |                               | Fault Injection,| | - Error: Clock                           | | `ClockErrorFirstCycle`_                                                        |
///        |                               | Interface       | | - Success                                | | `LoadSingleSoftwareCluster`_                                                   |
///        |                               |                 | | Loop                                     | |                                                                                |
///        |                               |                 | | - Error: Clock                           | | Skipped: Fault injection adds test complexity, to again proof internal         |
///        |                               |                 | |                                          | | interface (rb-phmd->PhmDaemon.startCyclicExec()) as in `ClockErrorFirstCycle`_ |
///        |                               |                 | | - Error: Process updates distribution    | | Binary test: :need:`TS_BINARY_WATCHDOG-FIRE-WHEN-ERROR-READING-PROCESS-STATES` |
///        |                               |                 | | - Success: Process updates distribution  | | Binary test: :need:`TS_BINARY_MODE_DEPENDENCY_FGSTATECHANGE_CONFIGCHANGE`      |
///        |                               |                 | | - Read Supervised Entities               | | Binary test: :need:`TS_BINARY_SUPERVISED-ENTITY-CHECKPOINTS`                   |
///        |                               |                 | | - Evaluate Supervisions                  | | Interaction with Supervision component is verified by:                         |
///        |                               |                 | |                                          | | - Binary test: :need:`TS_BINARY_ALIVE-MIN-MAX`                                 |
///        |                               |                 | |                                          | | - Binary test: :need:`TS_BINARY_DEADLINE-MAX-ERROR`                            |
///        |                               |                 | |                                          | | - Binary test: :need:`TS_BINARY_test_LOGICAL-START-AT-NON-INITIAL-NEG`         |
///        |                               |                 | |                                          | | - Binary test: :need:`TS_BINARY_LOCAL-DEACTIVATED-OK`                          |
///        |                               |                 | |                                          | | - Binary test: :need:`TS_BINARY_GLOBAL-OK-TO-STOPPED`                          |
///        |                               |                 | | - Recovery handler Invocation            | | Binary test: :need:`TS_BINARY_WATCHDOG-SERVICING-NOTIFICATION-NOT-TIMEOUT`     |
///        |                               |                 | |   - Ok                                   | |                                                                                |
///        |                               |                 | |     - Service 0 watchdogs                | | :need:`TS_BINARY_WATCHDOG-NOT-CONFIGURED`                                      |
///        |                               |                 | |     - Service 1 watchdogs                | | :need:`TS_BINARY_SINGLE-WATCHDOG`                                              |
///        |                               |                 | |     - Service multiple watchdogs         | | :need:`TS_BINARY_TWO-WATCHDOGS`                                                |
///        |                               |                 | |   - Timeout (Fire Watchdog reaction)     | |                                                                                |
///        |                               |                 | |     - Fire reaction 0 watchdogs          | | Binary test: :need:`TS_BINARY_RECOVERY-HANDLER-NOT-AVAILABLE`                  |
///        |                               |                 | |     - Fire reaction 1 watchdog           | | Binary test: :need:`TS_BINARY_WATCHDOG-FIRING-NOTIFICATION-TIMEOUT`            |
///        |                               |                 | |     - Fire reaction multiple watchdogs   | | Binary test: :need:`TS_BINARY_WATCHDOG-FIRE-TWO_WATCHDOGS`                     |
///        |                               |                 | | - Terminate request (Signal handler)     | | Binary test: :need:`TS_BINARY_PHMD-TERMINATION-SLEEP-INTERRUPT`                |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///        | Shutdown                      | Equivalence,    | | - Disable watchdog devices               | | `InitializeMultipleWatchdogs`_                                                 |
///        |                               | Fault Injection | | - ara core deinitialize                  | |                                                                                |
///        |                               |                 | |   - Error                                | | `AraCoreDeinitializeFails`_                                                    |
///        |                               |                 | |   - Success                              | | `LoadSingleSoftwareCluster`_                                                   |
///        +-------------------------------+-----------------+--------------------------------------------+----------------------------------------------------------------------------------+
///
///      | Interface tests:
///      | The :need:`SC_BOSCH_VRTE_SAF_DAEMON` interfaces are tested as following.
///      | In addition to the component interfaces selected interfaces of the binary :need:`SB_EXE_RB-PHMD` are verified as well.
///
///        +----------------------------------+-------------------------------------------------+
///        | Interface                        | Test details                                    |
///        +----------------------------------+-------------------------------------------------+
///        | | Package: core-types            | Refer to table above ara core de/initialize     |
///        | | (Binary: IF_ARA_CORE_DATATYPES,|                                                 |
///        | | IF_ARA_CORE_INIT)              |                                                 |
///        +----------------------------------+-------------------------------------------------+
///        | Package: exm-executionclient-lib | Indirectly proven by Initialize 1st cycle       |
///        | (Binary: IF_ARA_EXEC_CLIENT)     |                                                 |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Watchdog              | | Refer to table above:                         |
///        | (Binary: IF_WATCHDOG_DEVICE)     | | - Watchdog initialization                     |
///        |                                  | | - Watchdog enable                             |
///        |                                  | | - Service Watchdog                            |
///        |                                  | | - Fire Watchdog reaction                      |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Timers                | | Refer to table above:                         |
///        |                                  | | - CycleTimer initialization                   |
///        |                                  | | - Clock                                       |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Recovery              | | Refer to table above:                         |
///        |                                  | | - Recovery handler Invocation (Ok, Timeout)   |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Supervision           | | Refer to table above:                         |
///        |                                  | | - Evaluate Supervisions                       |
///        |                                  | | - Process updates distribution (indirectly)   |
///        |                                  | | - Recovery handler Invocation (indirectly)    |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Logging               | Indirectly proven by binary tests, as they set  |
///        |                                  | log expectations (positive and/or negative).    |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Interface EXM         | | Refer to table above:                         |
///        |                                  | | - Process updates distribution                |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Interface Application | | Refer to table above:                         |
///        |                                  | | - Read Supervised Entities                    |
///        +----------------------------------+-------------------------------------------------+
///        | | Component: Factory             | | Refer to table above:                         |
///        | | (Binary: IF_STR_FLATCFG)       | | - Factory (Error, Single/Multiple SWCL)       |
///        +----------------------------------+-------------------------------------------------+
///        | Component: Common                | | Refer to table above:                         |
///        |                                  | | - Ignore terminate signals                    |
///        |                                  | | - Support shutdown                            |
///        +----------------------------------+-------------------------------------------------+
///        | | Command line                   | | Refer to table above:                         |
///        | | (Binary: IF_PHM_CLI)           | | - Startup request                             |
///        +----------------------------------+-------------------------------------------------+
///
///      Requirement based tests:
///
///        +-----------------------------------------------------------------+--------------------------------------------------+
///        | Requirement                                                     | Test details                                     |
///        +-----------------------------------------------------------------+--------------------------------------------------+
///        | All 'no_test' tagged requirements                               | Intentionally covered by qualification test only |
///        |                                                                 | (unit or binary test)                            |
///        +-----------------------------------------------------------------+--------------------------------------------------+
///        | :need:`SWS_SAF_WATCHDOG_DEVICE_TIMEOUT_00005`,                  | | Refer to table above:                          |
///        | :need:`SWS_SAF_SUPPORT_NO_WATCHDOG_00010`,                      | | - Initialization                               |
///        | :need:`SWS_SAF_PHM_SUPPORTS_MULTIPLE_WATCHDOGS_00016`           | |   - Normal startup request                     |
///        |                                                                 | |     - Success: Watchdog initialization         |
///        +-----------------------------------------------------------------+--------------------------------------------------+
///
///      **Test cases**
///
///      .. doxygenpage:: DaemonCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class Daemon_SCT : public ::testing::Test
{
public:
    Daemon_SCT()
    {
        (void)getBaseEcuCfgPath();
    }

    void SetUp() override
    {
        araCoreInitializationMock_ptr = araCoreInitializationMock;
        mockTimeSpecSec = 1;
        mockTimeSpecNanoSec = 10 * 1000 * 1000;
        common::PhmSignalHandler::receivedTerminationSignal = false;
    }
    void TearDown() override
    {
        s_mockNewfailNewOperation = false;
        s_mockNewSizeOfElementInWhichAllocationToFail = 0;
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(araCoreInitializationMock_ptr.lock().get()));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(common::s_mockPhmSignalHandler_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(recovery::s_mockNotification_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_mockCycleTimeValidator_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(watchdog::s_mockDeviceIf_p));
    }

    int main_default_args()
    {
        char* argv[] = {const_cast<char*>("./filename"), nullptr};
        return rb_phmd_main(1, argv);
    }

    static const std::string& getBaseEcuCfgPath(void)
    {
        static const std::string baseEcuCfgPath{getenv(getEcuCfgVar())};
        return baseEcuCfgPath;
    }

    static const char* getEcuCfgVar(void)
    {
        static const char* ecuCfgVar{"ECUCFG_ENV_VAR_ROOTFOLDER"};
        return ecuCfgVar;
    }

    void setEcuCfgFolder(std::string f_folder)
    {
        if (f_folder.at(0) == '/')
        {
            ASSERT_EQ(setenv(getEcuCfgVar(), f_folder.c_str(), 1), 0);
        }
        else
        {
            std::string configFolder{getBaseEcuCfgPath() + "/" + f_folder};
            ASSERT_EQ(setenv(getEcuCfgVar(), configFolder.c_str(), 1), 0);
        }
    }

    enum class InjectError
    {
        None,
        AraCoreInitialize,
        AraCoreDeinitialize,
        BadAlloc20SwCluster,
        CycleTimerInitialize,
        IgnoreTerminateSignals,
        ProxyInitialize,
        ShutdownEnable,
        WatchdogInit,
        WatchdogEnable
    };

    void expectCalls(InjectError f_initError,
                     const ara::core::Vector<std::tuple<ara::core::String, int32_t>> f_wdgConfig = {},
                     bool f_isSupportShutdown = false)
    {
        if (f_wdgConfig.size() > 0)
        {
            expectWatchdogDeviceInteraction(f_initError, f_wdgConfig);
        }

        ara::core::Result<void> returnOk{};
        ara::core::Result<void> returnError{ara::core::Result<void>::FromError(ara::core::CoreErrc::kInvalidArgument)};

        if (f_initError == InjectError::BadAlloc20SwCluster)
        {
            s_mockNewfailNewOperation = true;
            s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(daemon::SwClusterHandler) * 20;
            // Clear of static variables is done in TearDown()
        }

        if (f_initError == InjectError::IgnoreTerminateSignals)
        {
            EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).Times(1).WillOnce(Return(false));
            return;
        }
        else
        {
            EXPECT_CALL(*common::s_mockPhmSignalHandler_p, ignoreTerminationSignals()).Times(1).WillOnce(Return(true));
        }

        if (f_initError == InjectError::AraCoreInitialize)
        {
            EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).Times(1).WillOnce(Return(returnError));
            return;
        }
        else
        {
            EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Initialize()).Times(1).WillOnce(Return(returnOk));
        }

        if (f_initError == InjectError::ProxyInitialize)
        {
            EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).WillRepeatedly(Return(false));
        }
        else
        {
            EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).WillRepeatedly(Return(true));
        }

        if (f_isSupportShutdown)
        {
            if (f_initError == InjectError::ShutdownEnable)
            {
                EXPECT_CALL(*common::s_mockPhmSignalHandler_p, registerHandler()).Times(1).WillOnce(Return(false));
            }
            else
            {
                EXPECT_CALL(*common::s_mockPhmSignalHandler_p, registerHandler()).Times(1).WillOnce(Return(true));
            }
        }

        if (f_initError == InjectError::CycleTimerInitialize)
        {
            EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _)).WillOnce(Return(0));
            EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).Times(1).WillOnce(Return(returnOk));
            return;
        }
        else
        {
            EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, adjustCycleTimeOnClockAccuracy(_, _))
                .WillRepeatedly(Return(10 * 1000 * 1000));
        }

        EXPECT_CALL(*timers::s_mockCycleTimeValidator_p, getMonotonicClockAccuracy(_))
            .WillRepeatedly(Return(1 * 1000 * 1000));

        if (f_initError == InjectError::AraCoreDeinitialize)
        {
            EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).Times(1).WillOnce(Return(returnError));
        }
        else
        {
            EXPECT_CALL(*araCoreInitializationMock_ptr.lock(), Deinitialize()).WillRepeatedly(Return(returnOk));
        }
    }

    void expectWatchdogDeviceInteraction(InjectError f_initError,
                                         const ara::core::Vector<std::tuple<ara::core::String, int32_t>> f_wdgConfig)
    {
        const std::int32_t numberOfWatchdogs = static_cast<std::int32_t>(f_wdgConfig.size());
        const std::int32_t fileDescriptor = 0;
        for (const auto& config : f_wdgConfig)
        {
            if (f_initError == InjectError::WatchdogInit)
            {
                EXPECT_CALL(*watchdog::s_mockDeviceIf_p, open(::testing::StrEq(std::get<0>(config).c_str()), _))
                    .Times(1)
                    .WillOnce(Return(-1));
            }
            else
            {
                EXPECT_CALL(*watchdog::s_mockDeviceIf_p, open(::testing::StrEq(std::get<0>(config).c_str()), _))
                    .Times(1)
                    .WillOnce(Return(0));
                EXPECT_CALL(*watchdog::s_mockDeviceIf_p,
                            ioctl(fileDescriptor, WDIOC_SETTIMEOUT, testing::Pointee(std::get<1>(config))))
                    .Times(1)
                    .WillRepeatedly(Return(0));
            }
        }
        EXPECT_CALL(*watchdog::s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_GETTIMEOUT, _)).WillRepeatedly(Return(0));
        EXPECT_CALL(*watchdog::s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_GETTIMELEFT, _)).WillRepeatedly(Return(0));
        if (f_initError == InjectError::WatchdogEnable)
        {
            EXPECT_CALL(*watchdog::s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_SETOPTIONS, _))
                .WillRepeatedly(Return(0));
            // fail on first watchdog
            EXPECT_CALL(*watchdog::s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_SETOPTIONS, _))
                .Times(1)
                .WillRepeatedly(Return(-1))
                .RetiresOnSaturation();
        }
        else
        {
            EXPECT_CALL(*watchdog::s_mockDeviceIf_p, ioctl(fileDescriptor, WDIOC_SETOPTIONS, _))
                .WillRepeatedly(Return(0));
        }
        if (f_initError != InjectError::WatchdogInit && f_initError != InjectError::WatchdogEnable)
        {
            EXPECT_CALL(*watchdog::s_mockDeviceIf_p, close(_)).Times(numberOfWatchdogs).WillRepeatedly(Return(0));
        }
    }

protected:
    std::shared_ptr<AraCoreInitializationMock> araCoreInitializationMock{std::make_shared<AraCoreInitializationMock>()};
    test::LogCheck logCheck;
};

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Ignore Terminate Signals fails**
///
/// _`IgnoreTerminateSignalsFails`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Call main() with no arguments                          |
///           | Inject error: Ignore Termination Signals fails         | main() returns EXIT_FAILURE
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, IgnoreTerminateSignalsFails)
{
    expectCalls(InjectError::IgnoreTerminateSignals);
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ara::core::Initialize fails**
///
/// _`AraCoreInitializeFails`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Call main() with no arguments                          |
///           | Inject error: ara core initialize fails                | main() returns EXIT_FAILURE
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, AraCoreInitializeFails)
{
    expectCalls(InjectError::AraCoreInitialize);
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Enable Shutdown support fails**
///
/// _`EnableShutdownSupportFails`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - single_watchdog                                    |
///           |     containing config for ct_daemon_0                  |
///           |     and core config with 1 watchdog                    |
///           |     - Support shutdown enabled                         |
///           |     - 0: /dev/watchdog, 2000ms (QNX & Linux)           |
///     2     | Call main() with                                       | main() returns EXIT_FAILURE
///           |   - no arguments                                       |
///           |   - Inject error: register signal handler fails        |
///           |                                                        |
///           |                                                        |
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, EnableShutdownSupportFails)
{
    setEcuCfgFolder("single_watchdog");
    expectCalls(InjectError::ShutdownEnable, {}, true);

    logCheck.capture();
    common::PhmSignalHandler::receivedTerminationSignal = true;
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Shutdown enabled: true"}, {"ERROR", "Initialization failed"}}, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Proxy initialization for Recovery fails**
///
/// _`ProxyInitializeFails`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - single_software_cluster                            |
///           |     containing config for ct_daemon_0                  |
///     2     | Call main() with no arguments                          |
///           | Inject error: proxy initialize for recovery fails      | main() returns EXIT_FAILURE
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, ProxyInitializeFails)
{
    setEcuCfgFolder("single_software_cluster");
    expectCalls(InjectError::ProxyInitialize);

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Software Cluster Handler", "unable to construct"}}, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: No software cluster to load**
///
/// _`NoSoftwareCluster`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - /opt/vrte/etc                                      |
///           |     folder does not contain software cluster config    |
///     2     | Call main() with                                       | main() returns EXIT_SUCCESS
///           |   - no arguments                                       |
///           |   - immediate terminate request                        |
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, NoSoftwareCluster)
{
    setEcuCfgFolder("/opt/vrte/etc");
    expectCalls(InjectError::None);

    logCheck.capture();
    common::PhmSignalHandler::receivedTerminationSignal = true;
    EXPECT_EQ(main_default_args(), EXIT_SUCCESS);
    logCheck.expectLogs(__LINE__, {{"WARN", "starting without any software cluster"}}, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Load single software cluster**
///
/// _`LoadSingleSoftwareCluster`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - single_software_cluster                            |
///           |     containing config for ct_daemon_0                  |
///           |   - No PHM machine config (use default config)         |
///     2     | Call main() with                                       | Successful construction logs:
///           |   - no arguments                                       | - Software cluster: "ct_daemon_0"
///           |   - immediate terminate request                        | - Process States: 10
///           |                                                        | - Supervised entity interface IPCs: 20
///           |                                                        | - Supervised entity interfaces: 20
///           |                                                        | - Supervision checkpoints: 100
///           |                                                        | - Alive supervisions: 100
///           |                                                        | - Deadline supervisions: 80
///           |                                                        | - Logical supervisions: 20
///           |                                                        | - Local supervisions: 20
///           |                                                        | - Global supervisions: 20
///           |                                                        | - Recovery notifications: 20
///           |                                                        | main() returns EXIT_SUCCESS
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, LoadSingleSoftwareCluster)
{
    setEcuCfgFolder("single_software_cluster");
    expectCalls(InjectError::None);

    logCheck.capture();
    common::PhmSignalHandler::receivedTerminationSignal = true;
    EXPECT_EQ(main_default_args(), EXIT_SUCCESS);
    logCheck.expectLogs(__LINE__,
                        {{"INFO", "No PHM Machine Configuration found", "Using default configuration"},
                         {"DEBUG:", "Software Cluster", "ct_daemon_0"},
                         {"DEBUG", "Number of constructed Process States", "10"},
                         {"DEBUG", "Number of constructed supervised entity interface IPCs", "20"},
                         {"DEBUG", "Number of constructed supervised entity interfaces", "20"},
                         {"DEBUG", "Number of constructed supervision checkpoints", "100"},
                         {"DEBUG", "Number of constructed alive supervisions", "100"},
                         {"DEBUG", "Number of constructed deadline supervisions", "80"},
                         {"DEBUG", "Number of constructed logical supervisions", "20"},
                         {"DEBUG", "Number of constructed local supervisions", "20"},
                         {"DEBUG", "Number of constructed global supervisions", "20"},
                         {"DEBUG", "Number of constructed recovery notifications", "20"}},
                        true /*permissive*/);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Load Multiple software cluster**
///
/// _`LoadMultipleSoftwareCluster`
///
/// ========= ============================================= ============================================================
/// Test Step Description                                   Expected Result
/// ========= ============================================= ============================================================
///     1     | Set ECUCFG env variable to load folder      |
///           |   - multiple_software_cluster               |
///           |     containing config for ct_daemon_[0..19] |
///     2     | Call main() with                            | Successful construction logs:
///           |   - no arguments                            | - Software Cluster: ct_daemon_[0..19]
///           |   - immediate terminate request             | - SupervisedEntityInterface:
///           |                                             |   - "phm_phmtestproc[0..9]_ct_daemon_[0..19]"
///           |                                             |   - (all combinations)
///           |                                             | - AliveSupervision:
///           |                                             |   - "AliveSupervision_phmtestproc[0..9]_ct_daemon_[0..19]"
///           |                                             |   - (all combinations)
///           |                                             | main() returns EXIT_SUCCESS
/// ========= ============================================= ============================================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, LoadMultipleSoftwareCluster)
{
    setEcuCfgFolder("multiple_software_cluster");
    expectCalls(InjectError::None);

    logCheck.capture();
    common::PhmSignalHandler::receivedTerminationSignal = true;
    EXPECT_EQ(main_default_args(), EXIT_SUCCESS);
    std::vector<std::vector<std::string>> expectedLogs{};
    for (uint8_t numCluster{0U}; numCluster < 20; ++numCluster)
    {
        expectedLogs.push_back({"DEBUG:", "Software Cluster", "ct_daemon_" + std::to_string(numCluster)});
        for (uint8_t numProc{0U}; numProc < 10; ++numProc)
        {
            expectedLogs.push_back(
                {"DEBUG", "Successfully created SupervisedEntityInterface",
                 "phm_phmtestproc" + std::to_string(numProc) + "_ct_daemon_" + std::to_string(numCluster)});
            expectedLogs.push_back({"DEBUG", "Successfully created alive supervision",
                                    "AliveSupervision_phmtestproc" + std::to_string(numProc) + "_ct_daemon_" +
                                        std::to_string(numCluster)});
        }
    }
    logCheck.expectLogs(__LINE__, expectedLogs, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CycleTimer initialization fails**
///
/// _`CycleTimerInitializeFails`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - single_software_cluster                            |
///           |     containing config for ct_daemon_0                  |
///     2     | Call main() with no arguments                          | main() returns EXIT_FAILURE
///           | Inject error: CycleTimer initialize fails              |
///           |   Error injection via invalid cycle time 0             |
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, CycleTimerInitializeFails)
{
    setEcuCfgFolder("single_software_cluster");
    expectCalls(InjectError::CycleTimerInitialize);

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"ERROR", "CycleTimer instance failed"}}, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Watchdog initialization fails**
///
/// _`WatchdogInitializeFails`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - single_watchdog                                    |
///           |     containing config for ct_daemon_0                  |
///           |     and core config with 1 watchdog                    |
///           |     - 0: /dev/watchdog, 2000ms (QNX & Linux)           |
///     2     | Call main() with no arguments                          | main() returns EXIT_FAILURE
///           | Inject error: Watchdog initialization                  |
///           |   Error injection via open device file error           |
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, WatchdogInitializeFails)
{
    setEcuCfgFolder("single_watchdog");
    const ara::core::Vector<std::tuple<ara::core::String, int32_t>> wdgConfig{std::make_tuple("/dev/watchdog", -1)};
    expectCalls(InjectError::WatchdogInit, wdgConfig, true);

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Enabling of watchdog failed"}}, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Exception during initialization**
///
/// _`ExceptionDuringInitialization`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - multiple_software_cluster                          |
///           |     containing config for ct_daemon_[0..19]            |
///     2     | Call main() with no arguments                          | main() returns EXIT_FAILURE
///           | Inject error: Exception bad::alloc                     |
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, ExceptionDuringInitialization)
{
    setEcuCfgFolder("multiple_software_cluster");
    expectCalls(InjectError::BadAlloc20SwCluster);

    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful initialize single watchdogs**
///
/// _`InitializeSingleWatchdog`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - single_watchdog                                    |
///           |     containing config for ct_daemon_0                  |
///           |     and core config with 1 watchdog                    |
///           |     - Support shutdown enabled                         |
///           |     - 0: /dev/watchdog, 2000ms (QNX & Linux)           |
///     2     | Call main() with                                       | Valid watchdog file interaction:
///           |   - no arguments                                       | - open() corresponding device files (see 1:)
///           |   - immediate terminate request                        | - ioctl(_, WDIOC_SETTIMEOUT, ..)
///           |                                                        |   - see 1: for values (QNX: ms) (Linux: sec)
///           |                                                        | main() returns EXIT_SUCCESS
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, InitializeSingleWatchdog)
{
    setEcuCfgFolder("single_watchdog");

#ifndef __QNXNTO__
    // For Linux timeout values are in seconds
    const ara::core::Vector<std::tuple<ara::core::String, int32_t>> wdgConfig{std::make_tuple("/dev/watchdog", 2)};
#else
    // For QNX timeout values are in milliseconds
    const ara::core::Vector<std::tuple<ara::core::String, int32_t>> wdgConfig{std::make_tuple("/dev/watchdog", 2000)};
#endif
    expectCalls(InjectError::None, wdgConfig, true);

    logCheck.capture();
    common::PhmSignalHandler::receivedTerminationSignal = true;
    EXPECT_EQ(main_default_args(), EXIT_SUCCESS);

    std::vector<std::vector<std::string>> expectedLogs{};
    expectedLogs.push_back({"DEBUG", "Shutdown enabled: true"});
#ifndef __QNXNTO__
    expectedLogs.push_back({"INFO", "Watchdog", std::get<0>(wdgConfig[0]).c_str(), "timeout",
                            std::to_string(std::get<1>(wdgConfig[0]) * 1000)});
#else
    expectedLogs.push_back(
        {"INFO", "Watchdog", std::get<0>(wdgConfig[0]).c_str(), "timeout", std::to_string(std::get<1>(wdgConfig[0]))});
#endif
    logCheck.expectLogs(__LINE__, expectedLogs, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Error multiple machine configs**
///
/// _`ErrorMultipleMachineConfigs`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - multiple_core_configs                              |
///           |     containing 2 phmcore (machine) configs             |
///     2     | Call main() with                                       | main() returns EXIT_FAILURE
///           |   - no arguments                                       |
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, ErrorMultipleMachineConfigs)
{
    setEcuCfgFolder("multiple_core_configs");
    expectCalls(InjectError::None);

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Found 2 machine configurations"}}, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Single watchdog enable fails**
///
/// _`SingleWatchdogEnableFails`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - single_watchdog                                    |
///           |     containing config for ct_daemon_0                  |
///           |     and core config with 1 watchdog                    |
///           |     - 0: /dev/watchdog, 2000ms (QNX & Linux)           |
///     2     | Call main() with                                       | Enable watchdog fails
///           |   - no arguments                                       | - Expect log: ERROR "WDIOS_ENABLECARD failed"
///           |   - inject fault watchdog enable fails                 | - main() returns EXIT_FAILURE
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, SingleWatchdogEnableFails)
{
    setEcuCfgFolder("single_watchdog");

#ifndef __QNXNTO__
    // For Linux timeout values are in seconds
    const ara::core::Vector<std::tuple<ara::core::String, int32_t>> wdgConfig{std::make_tuple("/dev/watchdog", 2)};
#else
    // For QNX timeout values are in milliseconds
    const ara::core::Vector<std::tuple<ara::core::String, int32_t>> wdgConfig{std::make_tuple("/dev/watchdog", 2000)};
#endif
    expectCalls(InjectError::WatchdogEnable, wdgConfig, true);

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Watchdog", std::get<0>(wdgConfig[0]).c_str(), "WDIOS_ENABLECARD failed"}},
                        true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful initialize multiple watchdogs**
///
/// _`InitializeMultipleWatchdogs`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - multiple_watchdogs                                 |
///           |     containing config for ct_daemon_0                  |
///           |     and core config with 10 watchdogs                  |
///           |     - 0: /dev/watchdog0, 100ms (QNX) 1sec (Linux)(Min) |
///           |     - 1: /dev/watchdog1, 200ms (QNX) 2sec (Linux)      |
///           |     - 2: /dev/watchdog2, 300ms (QNX) 3sec (Linux)      |
///           |     - 3: /dev/watchdog3, 400ms (QNX) 4sec (Linux)      |
///           |     - 4: /dev/watchdog4, 500ms (QNX) 5sec (Linux)      |
///           |     - 5: /dev/watchdog5, 600ms (QNX) 6sec (Linux)      |
///           |     - 6: /dev/watchdog6, 700ms (QNX) 7sec (Linux)      |
///           |     - 7: /dev/watchdog7, 800ms (QNX) 8sec (Linux)      |
///           |     - 8: /dev/watchdog8, 900ms (QNX) 9sec (Linux)      |
///           |     - 9: /dev/watchdog9, 30sec (QNX/Linux)(Max)        |
///     2     | Call main() with                                       | Valid watchdog file interaction:
///           |   - no arguments                                       | - open() corresponding device files (see 1:)
///           |   - immediate terminate request                        | - ioctl(_, WDIOC_SETTIMEOUT, ..)
///           |                                                        |   - see 1: for values (QNX: ms) (Linux: sec)
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, InitializeMultipleWatchdogs)
{
    setEcuCfgFolder("multiple_watchdogs");

#ifndef __QNXNTO__
    // For Linux timeout values are in seconds
    const ara::core::Vector<std::tuple<ara::core::String, int32_t>> wdgConfig{
        std::make_tuple("/dev/watchdog0", 1), std::make_tuple("/dev/watchdog1", 2),
        std::make_tuple("/dev/watchdog2", 3), std::make_tuple("/dev/watchdog3", 4),
        std::make_tuple("/dev/watchdog4", 5), std::make_tuple("/dev/watchdog5", 6),
        std::make_tuple("/dev/watchdog6", 7), std::make_tuple("/dev/watchdog7", 8),
        std::make_tuple("/dev/watchdog8", 9), std::make_tuple("/dev/watchdog9", 30)};
#else
    // For QNX timeout values are in milliseconds
    const ara::core::Vector<std::tuple<ara::core::String, int32_t>> wdgConfig{
        std::make_tuple("/dev/watchdog0", 100), std::make_tuple("/dev/watchdog1", 200),
        std::make_tuple("/dev/watchdog2", 300), std::make_tuple("/dev/watchdog3", 400),
        std::make_tuple("/dev/watchdog4", 500), std::make_tuple("/dev/watchdog5", 600),
        std::make_tuple("/dev/watchdog6", 700), std::make_tuple("/dev/watchdog7", 800),
        std::make_tuple("/dev/watchdog8", 900), std::make_tuple("/dev/watchdog9", 30000)};
#endif
    expectCalls(InjectError::None, wdgConfig, true);

    logCheck.capture();
    common::PhmSignalHandler::receivedTerminationSignal = true;
    EXPECT_EQ(main_default_args(), EXIT_SUCCESS);
    std::vector<std::vector<std::string>> expectedLogs{};
    for (auto& wdg : wdgConfig)
    {
#ifndef __QNXNTO__
        expectedLogs.push_back(
            {"INFO", "Watchdog", std::get<0>(wdg).c_str(), "timeout", std::to_string(std::get<1>(wdg) * 1000)});
#else
        expectedLogs.push_back(
            {"INFO", "Watchdog", std::get<0>(wdg).c_str(), "timeout", std::to_string(std::get<1>(wdg))});
#endif
    }
    logCheck.expectLogs(__LINE__, expectedLogs, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Initialize multiple watchdogs and one enable fails**
///
/// _`MultipleWatchdogsOneEnableFails`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - multiple_watchdogs                                 |
///           |     containing config for ct_daemon_0                  |
///           |     and core config with 10 watchdogs                  |
///           |     - 0: /dev/watchdog0, 100ms (QNX) 1sec (Linux)(Min) |
///           |     - 1: /dev/watchdog1, 200ms (QNX) 2sec (Linux)      |
///           |     - 2: /dev/watchdog2, 300ms (QNX) 3sec (Linux)      |
///           |     - 3: /dev/watchdog3, 400ms (QNX) 4sec (Linux)      |
///           |     - 4: /dev/watchdog4, 500ms (QNX) 5sec (Linux)      |
///           |     - 5: /dev/watchdog5, 600ms (QNX) 6sec (Linux)      |
///           |     - 6: /dev/watchdog6, 700ms (QNX) 7sec (Linux)      |
///           |     - 7: /dev/watchdog7, 800ms (QNX) 8sec (Linux)      |
///           |     - 8: /dev/watchdog8, 900ms (QNX) 9sec (Linux)      |
///           |     - 9: /dev/watchdog9, 30sec (QNX/Linux)(Max)        |
///     2     | Call main() with                                       | Enable watchdog0 fails
///           |   - no arguments                                       | - Expect log: ERROR "WDIOS_ENABLECARD failed"
///           |   - inject fault watchdog enable fails for watchdog0   | - main() returns EXIT_FAILURE
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, MultipleWatchdogsOneEnableFails)
{
    setEcuCfgFolder("multiple_watchdogs");

#ifndef __QNXNTO__
    // For Linux timeout values are in seconds
    const ara::core::Vector<std::tuple<ara::core::String, int32_t>> wdgConfig{
        std::make_tuple("/dev/watchdog0", 1), std::make_tuple("/dev/watchdog1", 2),
        std::make_tuple("/dev/watchdog2", 3), std::make_tuple("/dev/watchdog3", 4),
        std::make_tuple("/dev/watchdog4", 5), std::make_tuple("/dev/watchdog5", 6),
        std::make_tuple("/dev/watchdog6", 7), std::make_tuple("/dev/watchdog7", 8),
        std::make_tuple("/dev/watchdog8", 9), std::make_tuple("/dev/watchdog9", 30)};
#else
    // For QNX timeout values are in milliseconds
    const ara::core::Vector<std::tuple<ara::core::String, int32_t>> wdgConfig{
        std::make_tuple("/dev/watchdog0", 100), std::make_tuple("/dev/watchdog1", 200),
        std::make_tuple("/dev/watchdog2", 300), std::make_tuple("/dev/watchdog3", 400),
        std::make_tuple("/dev/watchdog4", 500), std::make_tuple("/dev/watchdog5", 600),
        std::make_tuple("/dev/watchdog6", 700), std::make_tuple("/dev/watchdog7", 800),
        std::make_tuple("/dev/watchdog8", 900), std::make_tuple("/dev/watchdog9", 30000)};
#endif
    expectCalls(InjectError::WatchdogEnable, wdgConfig, true);

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Watchdog", std::get<0>(wdgConfig[0]).c_str(), "WDIOS_ENABLECARD failed"}},
                        true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Clock error in first cycle**
///
/// _`ClockErrorFirstCycle`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - single_software_cluster                            |
///           |     containing config for ct_daemon_0                  |
///     2     | Call main() with no arguments                          | main() returns EXIT_FAILURE
///           | Inject error: Invalid clock value 0ns                  |
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, ClockErrorFirstCycle)
{
    setEcuCfgFolder("single_software_cluster");
    expectCalls(InjectError::None);

    mockTimeSpecSec = 0;
    mockTimeSpecNanoSec = 0;

    logCheck.capture();
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__, {{"ERROR:    Phm Daemon: Failed to get initial timestamp"}}, true);
}

/// @page DaemonCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ara core deinitialize fails**
///
/// _`AraCoreDeinitializeFails`
///
/// ========= ======================================================== ===============================================
/// Test Step Description                                              Expected Result
/// ========= ======================================================== ===============================================
///     1     | Set ECUCFG env variable to load folder                 |
///           |   - single_software_cluster                            |
///           |     containing config for ct_daemon_0                  |
///     2     | Call main() with                                       | Logs:
///           |   - no arguments                                       | - Software cluster: "ct_daemon_0"
///           |   - immediate terminate request                        | - "Received termination request"
///     3     | Inject error ara core deinitialize()                   | main() returns EXIT_FAILURE
/// ========= ======================================================== ===============================================
///
/// @endverbatim
/// @}
TEST_F(Daemon_SCT, AraCoreDeinitializeFails)
{
    setEcuCfgFolder("single_software_cluster");
    expectCalls(InjectError::AraCoreDeinitialize);

    logCheck.capture();
    common::PhmSignalHandler::receivedTerminationSignal = true;
    EXPECT_EQ(main_default_args(), EXIT_FAILURE);
    logCheck.expectLogs(__LINE__,
                        {{"INFO", "No PHM Machine Configuration found", "Using default configuration"},
                         {"DEBUG:", "Software Cluster", "ct_daemon_0"},
                         {"INFO:", "Received termination request"}},
                        true /*permissive*/);
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    delete common::s_mockPhmSignalHandler_p;
    delete recovery::s_mockNotification_p;
    delete timers::s_mockCycleTimeValidator_p;
    delete watchdog::s_mockDeviceIf_p;

    return result;
}

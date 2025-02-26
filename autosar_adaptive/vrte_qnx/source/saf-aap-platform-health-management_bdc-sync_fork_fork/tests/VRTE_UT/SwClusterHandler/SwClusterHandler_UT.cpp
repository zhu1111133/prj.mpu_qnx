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

#include "ara/core/vector.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

// Unit under test
#include "bosch/vrte/saf/daemon/SwClusterHandler.hpp"

// Required mocks
#include "MockAlive.hpp"
#include "MockCheckpointObserver.hpp"
#include "MockDeadline.hpp"
#include "MockFlatCfgFactory.hpp"
#include "MockGlobal.hpp"
#include "MockICheckpointSupervision.hpp"
#include "MockISupervision.hpp"
#include "MockLocal.hpp"
#include "MockLogical.hpp"
#include "MockNotification.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "MockProcessStateReader.hpp"
#include "MockSupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "mock_flatcfg.h"

using namespace bosch::vrte::saf;

using ::testing::_;
using ::testing::DoAll;
using ::testing::Exactly;
using ::testing::Invoke;
using ::testing::Matcher;
using ::testing::Return;

namespace tests
{
namespace unittests
{
// clang-format off
/// @brief Unit Test of SwClusterHandler class
///
/// @page SwClusterHandlerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SwClusterHandler_UT
///      :id: TS_UT_PHM-DAEMON
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_DAEMON
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         no_test_req_based,
///         test_interface,
///         test_fault_inj
///
///      **Test Scope**
///
///          This unit test case is to verify the creation, deletion and usage of SwClusterHandler worker objects.
///
///      **Test Design**
///
///          Google test with mocked interfaces for SwClusterHandler class.
///
///      **Test Method Rationales**
///
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | Method                           | Test Method     | Details                                    | Test case reference                                                     |
///        +==================================+=================+============================================+=========================================================================+
///        | Constructor                      | Equivalence,    | | - Invoke with SwCluster name             | | `VerifySwClusterHandlerConstruction`_                                 |
///        |                                  | Interface       | | - Invoke with emtpy name                 | | `VerifySwClusterHandlerConstruction`_                                 |
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | Move Constructor                 | Interface       | | None                                     | | `VerifyCyclicTriggers_MoveConstructor`_                               |
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | constructWorkers()               | Equivalence,    | | - success                                | | `VerifyConstructWorkers`_                                             |
///        |                                  | Fault Injection,| | - failure                                |                                                                         |
///        |                                  | Interface       | |   - initialize factory                   | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct Process States             | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct IPCs                       | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct Supervised Entity If.      | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct Checkpoints                | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct Alive Supervisions         | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct Deadline Supervisions      | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct Logical Supervisions       | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct Local Supervisions         | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct Global Supervisions        | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - construct Recovery Actions           | | `VerifyConstructWorkers`_                                             |
///        |                                  |                 | |   - initialize Recovery Actions          | | `VerifyConstructWorkers`_                                             |
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | performCyclicTriggers()          | Equivalence,    | | - Invoke without constructed elements    | | `VerifyCyclicTriggers_MoveConstructor`_                               |
///        |                                  | Fault Injection | | - Invoke with constructed elements       | | `VerifyCyclicTriggers_MoveConstructor`_                               |
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        | hasRecoveryNotificationTimeout() | Equivalence,    | | - Invoke without constructed elements    | | `CheckTimeout_WhenNoRecoveryConfigured`_                              |
///        |                                  | Fault Injection | | - Invoke with constructed elements       | |                                                                       |
///        |                                  | Interface       | |   - Timeout not expired                  | | `VerifyRecoveryNotificationTimeout`_                                  |
///        |                                  |                 | |   - Timeout expired                      | | `VerifyRecoveryNotificationTimeout`_                                  |
///        +----------------------------------+-----------------+--------------------------------------------+-------------------------------------------------------------------------+
///        
///          Requirement based testing is not applicable as there are no dedicated requirements for the SwClusterHandler class.
///          Boundery testing is not applicable because:
///
///              - Constructor only forwards the name of the software cluster.
///              - performCyclicTriggers() only forwards the time value.
///
///      **Test cases**
///
///      .. doxygenpage:: SwClusterHandlerTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on
class SwClusterHandler_Fixture : public ::testing::Test
{
public:
    SwClusterHandler_Fixture()
    {
    }

    void SetUp() override
    {
    }

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(factory::s_mockFlatCfgFactory_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifappl::s_mockSupervisedEntityIfDaemon_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessState_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(recovery::s_mockNotification_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockGlobal_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockAlive_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockDeadline_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockLogical_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockLocal_p));
    }

    void willReturnCreateProcessStates(bool f_returnVal, ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifexm::ProcessState can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createProcessStates(_, _))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_processStates_r](ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates,
                                                  const ifexm::ProcessStateReader& lambdaProcessStateReader)
                {
                    static_cast<void>(lambdaProcessStateReader);
                    std::swap(lambdaProcessStates, f_processStates_r);
                    return f_returnVal;
                }));
    }

    void willReturnCreateSupervisedEntityIpcs(bool f_returnVal,
                                              ara::core::Vector<ifappl::CheckpointIpcServer>& f_ipcServer)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ipc::IpcServer can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisedEntityIfIpcs(_))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_ipcServer](ara::core::Vector<ifappl::CheckpointIpcServer>& lambdaIpcServer)
                {
                    std::swap(lambdaIpcServer, f_ipcServer);
                    return f_returnVal;
                }));
    }

    void willReturnCreateSupervisedEntityInterfaces(bool f_returnVal,
                                                    ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::SupervisedEntityIfDaemon can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisedEntityIf(_, _, _))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_interfaces](ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& lambdaInterfaces,
                                             const ara::core::Vector<ifappl::CheckpointIpcServer>& lambdaIpcServers,
                                             const ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates)
                {
                    lambdaIpcServers.size();
                    lambdaProcessStates.size();
                    std::swap(lambdaInterfaces, f_interfaces);
                    return f_returnVal;
                }));
    }

    void willReturnCreateSupervisionCheckpoints(bool f_returnVal,
                                                ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisionCheckpoints(_, _, _))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_checkpoints](
                    ara::core::Vector<ifappl::CheckpointObserver>& lambdaCheckpoints,
                    const ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& lambdaInterfaces,
                    const ara::core::Vector<ifexm::ProcessState>& /*f_processStates_r*/)
                {
                    lambdaInterfaces.size();
                    std::swap(lambdaCheckpoints, f_checkpoints);
                    return f_returnVal;
                }));
    }

    void willReturnCreateGlobalSupervision(bool f_returnVal, ara::core::Vector<supervision::Global>& f_globals)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createGlobalSupervisions(_, _, _))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_globals](ara::core::Vector<supervision::Global>& lambdaGlobals,
                                          const ara::core::Vector<supervision::Local>& lambdaLocals,
                                          const ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates)
                {
                    lambdaLocals.size();
                    lambdaProcessStates.size();
                    std::swap(lambdaGlobals, f_globals);
                    return f_returnVal;
                }));
    }

    void willReturnCreateAliveSupervision(bool f_returnVal, ara::core::Vector<supervision::Alive>& f_Alive)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createAliveSupervisions(_, _, _))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_Alive](ara::core::Vector<supervision::Alive>& lambdaAlives,
                                        const ara::core::Vector<ifappl::CheckpointObserver>& lambdaCheckPointObserver,
                                        const ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates)
                {
                    lambdaCheckPointObserver.size();
                    lambdaProcessStates.size();
                    std::swap(lambdaAlives, f_Alive);
                    return f_returnVal;
                }));
    }

    void willReturnCreateDeadlineSupervision(bool f_returnVal, ara::core::Vector<supervision::Deadline>& f_Deadline)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createDeadlineSupervisions(_, _, _))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_Deadline](
                    ara::core::Vector<supervision::Deadline>& lambdaDeadlines,
                    const ara::core::Vector<ifappl::CheckpointObserver>& lambdaCheckPointObserver,
                    const ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates)
                {
                    lambdaCheckPointObserver.size();
                    lambdaProcessStates.size();
                    std::swap(lambdaDeadlines, f_Deadline);
                    return f_returnVal;
                }));
    }

    void willReturnCreateLogicalSupervision(bool f_returnVal, ara::core::Vector<supervision::Logical>& f_logical_r)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLogicalSupervisions(_, _, _))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_logical_r](
                    ara::core::Vector<supervision::Logical>& f_lambdaLogicals_r,
                    const ara::core::Vector<ifappl::CheckpointObserver>& /*lambdaCheckPointObserver*/,
                    const ara::core::Vector<ifexm::ProcessState>& /*lambdaProcessStates*/)
                {
                    std::swap(f_lambdaLogicals_r, f_logical_r);
                    return f_returnVal;
                }));
    }

    void willReturnCreateLocalSupervision(bool f_returnVal, ara::core::Vector<supervision::Local>& f_local_r)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_local_r](ara::core::Vector<supervision::Local>& f_lambdaLocals_r,
                                          ara::core::Vector<supervision::Alive>& /*f_alive_r*/,
                                          ara::core::Vector<supervision::Deadline>& /*f_deadline_r*/,
                                          ara::core::Vector<supervision::Logical>& /*f_logical_r*/)
                {
                    std::swap(f_lambdaLocals_r, f_local_r);
                    return f_returnVal;
                }));
    }

    void willReturnCreateRecoveryNotifications(bool f_returnVal,
                                               ara::core::Vector<recovery::Notification>& f_notification)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but recovery::Notification can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createRecoveryNotifications(_, _))
            .Times(1)
            .WillOnce(Invoke(
                [f_returnVal, &f_notification](ara::core::Vector<recovery::Notification>& lambdaNotification,
                                               ara::core::Vector<supervision::Global>& lambdaGlobalSups)
                {
                    lambdaGlobalSups.size();
                    std::swap(lambdaNotification, f_notification);
                    return f_returnVal;
                }));
    }

    ~SwClusterHandler_Fixture()
    {
    }

    const factory::MachineConfigFactory::SupervisionBufferConfig defaultBufferConfig{};
    ifexm::ProcessStateReader processStateReader;
    test::LogCheck logCheck;
};

/// @page SwClusterHandlerTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifySwClusterHandlerConstruction`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Expected Result
/// ========= ============================================================== ==============================
///     1     | Invoke constructor with an empty string for SwCluster        | Construct
///           |                                                              | - Log error message
///     2     | Invoke constructor with a string length > 0 for SwCluster    | Construct
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}

TEST_F(SwClusterHandler_Fixture, VerifyConstruction)
{
    ara::core::String swclName = "phm_SWcluster1";
    ara::core::String swclEmptyName = "";

    logCheck.capture();
    daemon::SwClusterHandler swcl1(swclEmptyName);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Software Cluster Handler", "name is empty"}});

    daemon::SwClusterHandler swcl2(swclName);
}
/// @page SwClusterHandlerTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyConstructWorkers`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Expected Result
/// ========= ============================================================== ==============================
///     1     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: true
///           | - Fault injection: none                                      |
///     2     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Factory intialization fails               |
///     3     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Process State creation fails              |
///     4     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: IPC creation fails                        |
///     5     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: SupervisedEntityIf creation fails         |
///     6     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Checkpoint creation fails                 |
///     7     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Alive Supervision creation fails          |
///     8     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Deadline Supervision creation fails       |
///     9     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Logical Supervision creation fails        |
///    10     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Local Supervision creation fails          |
///    11     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Global Supervision creation fails         |
///    12     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Recovery Notification creation fails      |
///    13     | Create SwClusterHandler instance                             |
///           | Invoke constructWorkers() with:                              | Return: false
///           | - Fault injection: Initialize Recovery Notification fails    |
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(SwClusterHandler_Fixture, VerifyConstructWorkers)
{
    flatcfg::FlatCfg flatcfg_p(flatbuffers::vrte::PHM{});
    bool isSuccessCreateWorkers = false;
    // Simulation of factory results
    // Process States
    ifexm::ProcessCfg processCfg1, processCfg2;
    processCfg1.processShortName = "process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "process2";
    processCfg2.processId = 2;
    ara::core::Vector<ifexm::ProcessState> processStates;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);
    // IPCs
    ara::core::Vector<ifappl::CheckpointIpcServer> ipcServers;
    ipcServers.reserve(2);
    ipcServers.emplace_back();
    ipcServers.emplace_back();
    // Interfaces
    ara::core::Vector<ifappl::SupervisedEntityIfDaemon> interfaces;
    interfaces.reserve(2);
    ifappl::CheckpointIpcServer ipcServer;
    interfaces.emplace_back(ipcServer, "phm_process1_instanceHash_prototype");
    interfaces.emplace_back(ipcServer, "phm_process1_instanceHash_prototype");

    // Checkpoints
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;
    checkpoints.emplace_back("CP1", 15, ifexm::s_mockProcessState_p);
    checkpoints.emplace_back("CP2", 25, ifexm::s_mockProcessState_p);
    checkpoints.emplace_back("CP3", 35, ifexm::s_mockProcessState_p);
    checkpoints.emplace_back("CP4", 45, ifexm::s_mockProcessState_p);
    checkpoints.emplace_back("CP5", 55, ifexm::s_mockProcessState_p);

    // Global Supervisions
    ara::core::Vector<supervision::Global> globals;

    ara::core::Vector<int16_t> refFunctionGroupStatesIds;
    ara::core::Vector<ifexm::ProcessState*> refProcesses;
    ara::core::Vector<timers::NanoSecondType> tolerances;
    supervision::GlobalSupervisionCfg defaultGlobalCfg(refFunctionGroupStatesIds, tolerances);
    globals.emplace_back(defaultGlobalCfg);
    globals.emplace_back(defaultGlobalCfg);

    // Recovery Notification
    ara::core::Vector<recovery::Notification> notification;
    recovery::NotificationConfig recoveryNotificationCfg;
    recoveryNotificationCfg.configName = "Recovery Notification 1";
    recoveryNotificationCfg.serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert";
    recoveryNotificationCfg.timeout = 0;
    notification.emplace_back(recoveryNotificationCfg);
    notification.emplace_back(recoveryNotificationCfg);

    supervision::AliveSupervisionCfg aliveSupervisionCfg1(checkpoints.at(4), refFunctionGroupStatesIds, refProcesses);
    ara::core::Vector<supervision::Alive> aliveSupervisions;
    aliveSupervisions.emplace_back(aliveSupervisionCfg1);

    supervision::DeadlineSupervisionCfg deadlineSupervisionCfg1(checkpoints.at(0), checkpoints.at(1),
                                                                refFunctionGroupStatesIds, refProcesses);
    ara::core::Vector<supervision::Deadline> deadlineSupervisions;
    deadlineSupervisions.emplace_back(deadlineSupervisionCfg1);

    supervision::LogicalSupervisionCfg logicalCfg(refFunctionGroupStatesIds, refProcesses);
    ara::core::Vector<supervision::Logical> logicalSupervisions;
    logicalSupervisions.emplace_back(logicalCfg);

    supervision::LocalSupervisionCfg localCfg;
    ara::core::Vector<supervision::Local> localSupervisions;
    localSupervisions.emplace_back(localCfg);

    // 1. Successful construction of worker objects
    timers::mockReturnValueGetMonotonicSystemClock = 10;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(true, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateRecoveryNotifications(true, notification);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(true, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(true, localSupervisions);
    SwClusterHandler_Fixture::willReturnCreateGlobalSupervision(true, globals);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(true, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(true, deadlineSupervisions);
    EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).Times(2).WillRepeatedly(Return(true));

    daemon::SwClusterHandler swcl3("phm_SWCluster3");
    logCheck.capture();
    isSuccessCreateWorkers = swcl3.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"}});
    ASSERT_EQ(isSuccessCreateWorkers, true);

    // 2. Abort construction of worker objects: init from FlatCfgFactory fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createProcessStates(_, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createDeadlineSupervisions(_, _, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createAliveSupervisions(_, _, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLogicalSupervisions(_, _, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _)).Times(0);

    daemon::SwClusterHandler swcl4("phm_SWCluster4");
    logCheck.capture();
    isSuccessCreateWorkers = swcl4.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 3. Abort construction of worker objects: Creation of process state fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(false, processStates);

    daemon::SwClusterHandler swcl5("phm_SWCluster5");
    logCheck.capture();
    isSuccessCreateWorkers = swcl5.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 4. Abort construction of worker objects: Creation of IPCs fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(false, ipcServers);

    daemon::SwClusterHandler swcl6("phm_SWCluster6");
    logCheck.capture();
    isSuccessCreateWorkers = swcl6.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 5. Abort construction of worker objects: Creation of SupervisedEntity Interfaces fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(false, interfaces);

    daemon::SwClusterHandler swcl7("phm_SWCluster7");
    logCheck.capture();
    isSuccessCreateWorkers = swcl7.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 6. Abort creation of workers: Creation of Checkpoints fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(false, checkpoints);

    daemon::SwClusterHandler swcl8("phm_SWCluster8");
    logCheck.capture();
    isSuccessCreateWorkers = swcl8.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 7. Abort creation of workers: Creation of Alive supervisions fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(true, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(false, aliveSupervisions);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createDeadlineSupervisions(_, _, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLogicalSupervisions(_, _, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _)).Times(0);

    daemon::SwClusterHandler swcl9("phm_SWCluster9");
    logCheck.capture();
    isSuccessCreateWorkers = swcl9.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 8. Abort creation of workers: Creation of Deadline supervisions fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(true, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(true, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(false, deadlineSupervisions);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLogicalSupervisions(_, _, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _)).Times(0);

    daemon::SwClusterHandler swcl10("phm_SWCluster10");
    logCheck.capture();
    isSuccessCreateWorkers = swcl10.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 9. Abort creation of workers: Creation of Logical supervisions fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(true, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(true, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(true, deadlineSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(false, logicalSupervisions);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _)).Times(0);

    daemon::SwClusterHandler swcl11("phm_SWCluster11");
    logCheck.capture();
    isSuccessCreateWorkers = swcl11.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 10. Abort creation of workers: Creation of Local supervisions fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(true, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(true, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(true, deadlineSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(true, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(false, localSupervisions);

    daemon::SwClusterHandler swcl12("phm_SWCluster12");
    logCheck.capture();
    isSuccessCreateWorkers = swcl12.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 11. Abort creation of workers: Creation of Global supervisions fails
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(true, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(true, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(true, deadlineSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(true, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(true, localSupervisions);
    SwClusterHandler_Fixture::willReturnCreateGlobalSupervision(false, globals);

    daemon::SwClusterHandler swcl13("phm_SWCluster13");
    logCheck.capture();
    isSuccessCreateWorkers = swcl13.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 12. Abort creation of workers: Creation of recoveryNotifications fails
    notification.emplace_back(recoveryNotificationCfg);
    notification.emplace_back(recoveryNotificationCfg);
    timers::mockReturnValueGetMonotonicSystemClock = 10;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(true, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(true, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(true, deadlineSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(true, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(true, localSupervisions);
    SwClusterHandler_Fixture::willReturnCreateGlobalSupervision(true, globals);
    SwClusterHandler_Fixture::willReturnCreateRecoveryNotifications(false, notification);

    daemon::SwClusterHandler swcl14("phm_SWCluster14");
    logCheck.capture();
    isSuccessCreateWorkers = swcl14.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 13. Abort creation of workers: Initialization of recoveryNotifications fails
    notification.emplace_back(recoveryNotificationCfg);
    notification.emplace_back(recoveryNotificationCfg);
    timers::mockReturnValueGetMonotonicSystemClock = 10;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(true, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(true, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(true, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(true, deadlineSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(true, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(true, localSupervisions);
    SwClusterHandler_Fixture::willReturnCreateGlobalSupervision(true, globals);
    SwClusterHandler_Fixture::willReturnCreateRecoveryNotifications(true, notification);
    EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(0);

    daemon::SwClusterHandler swcl15("phm_SWCluster15");
    logCheck.capture();
    isSuccessCreateWorkers = swcl15.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);
}
/// @page SwClusterHandlerTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyCyclicTriggers_MoveConstructor`
///
/// ========= ============================================================== ================================
/// Test Step Description                                                    Expected result
/// ========= ============================================================== ================================
///   Setup   | Create SwClusterHandler instance with:                       |
///           | - FC name: phm_SWCluster10                                   |
///     1     | Invoke performCyclicTriggers()                               | No calls to objects are done
///     2     | Successfull construct at least 1:                            | constructWorkers() returns
///           | - Supervised Entity Interface                                | success
///           | - Alive Supervision                                          |
///           | - Deadline Supervision                                       |
///           | - Logical Supervision                                        |
///           | - Local Supervision                                          |
///           | - Global Supervision                                         |
///           | - Recovery Notification                                      |
///     3     | Invoke performCyclicTriggers()                               | Calls to objects are done:
///           |                                                              | - SupervisedEntityInterface(s)
///           |                                                              |   - checkForNewData()
///           |                                                              | - Supervision(s)
///           |                                                              |   - evaluate()
///           |                                                              | - RecoveryNotification(s)
///           |                                                              |   - cyclicTrigger()
///     4     | Move construct SwClusterHandler2                             |
///     5     | Invoke performCyclicTriggers() on SwClusterHandler           | No calls to objects are done
///     6     | Invoke performCyclicTriggers() on SwClusterHandler2          | Calls to objects are done:
///           |                                                              | - SupervisedEntityInterface(s)
///           |                                                              |   - checkForNewData()
///           |                                                              | - Supervision(s)
///           |                                                              |   - evaluate()
///           |                                                              | - RecoveryNotification(s)
///           |                                                              |   - cyclicTrigger()
/// ========= ============================================================== ================================
///
/// @endverbatim
/// @}
TEST_F(SwClusterHandler_Fixture, VerifyCyclicTriggers)
{
    daemon::SwClusterHandler swClusterHandler("phm_SWCluster10");

    // Step 1
    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;
    EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfDaemon_p,
                checkForNewData(timers::mockReturnValueGetMonotonicSystemClock))
        .Times(0);
    EXPECT_CALL(*supervision::s_mockAlive_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*supervision::s_mockDeadline_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*supervision::s_mockLogical_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*supervision::s_mockLocal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*supervision::s_mockGlobal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*recovery::s_mockNotification_p, cyclicTrigger()).Times(0);
    swClusterHandler.performCyclicTriggers(timers::mockReturnValueGetMonotonicSystemClock);

    // Step 2
    flatcfg::FlatCfg flatcfg_p(flatbuffers::vrte::PHM{});
    // IPCs
    ara::core::Vector<ifappl::CheckpointIpcServer> ipcServers;
    ipcServers.reserve(2);
    ipcServers.emplace_back();
    ipcServers.emplace_back();
    // Interfaces
    ara::core::Vector<ifappl::SupervisedEntityIfDaemon> interfaces;
    ifappl::CheckpointIpcServer ipcServer;
    interfaces.reserve(2);
    interfaces.emplace_back(ipcServer, "phm_process1_instanceHash_prototype");
    interfaces.emplace_back(ipcServer, "phm_process1_instanceHash_prototype");
    // Checkpoints
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;
    checkpoints.emplace_back("CP1", 15, ifexm::s_mockProcessState_p);
    checkpoints.emplace_back("CP2", 25, ifexm::s_mockProcessState_p);
    checkpoints.emplace_back("CP3", 35, ifexm::s_mockProcessState_p);
    checkpoints.emplace_back("CP4", 45, ifexm::s_mockProcessState_p);
    checkpoints.emplace_back("CP5", 55, ifexm::s_mockProcessState_p);
    // Global Supervisions
    ara::core::Vector<supervision::Global> globals;

    ara::core::Vector<int16_t> refFunctionGroupStatesIds;
    ara::core::Vector<ifexm::ProcessState*> refProcesses;
    ara::core::Vector<timers::NanoSecondType> tolerances;
    supervision::GlobalSupervisionCfg defaultGlobalCfg(refFunctionGroupStatesIds, tolerances);
    globals.emplace_back(defaultGlobalCfg);
    globals.emplace_back(defaultGlobalCfg);

    ara::core::Vector<recovery::Notification> notification;
    recovery::NotificationConfig recoveryNotificationCfg;
    recoveryNotificationCfg.configName = "Recovery Notification 1";
    recoveryNotificationCfg.serviceInstanceSpecifierPath =
        "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
        "StmAdaptiveApp/PPortActionRedAlert";
    recoveryNotificationCfg.timeout = 0;
    notification.emplace_back(recoveryNotificationCfg);
    notification.emplace_back(recoveryNotificationCfg);

    supervision::AliveSupervisionCfg aliveSupervisionCfg1(checkpoints.at(4), refFunctionGroupStatesIds, refProcesses);
    ara::core::Vector<supervision::Alive> aliveSupervisions;
    aliveSupervisions.emplace_back(aliveSupervisionCfg1);

    supervision::DeadlineSupervisionCfg deadlineSupervisionCfg1(checkpoints.at(0), checkpoints.at(1),
                                                                refFunctionGroupStatesIds, refProcesses);
    ara::core::Vector<supervision::Deadline> deadlineSupervisions;
    deadlineSupervisions.emplace_back(deadlineSupervisionCfg1);

    supervision::LogicalSupervisionCfg logicalCfg(refFunctionGroupStatesIds, refProcesses);
    ara::core::Vector<supervision::Logical> logicalSupervisions;
    logicalSupervisions.emplace_back(logicalCfg);

    supervision::LocalSupervisionCfg localCfg;
    ara::core::Vector<supervision::Local> localSupervisions;
    localSupervisions.emplace_back(localCfg);

    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createProcessStates(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(true, ipcServers);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(true, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(true, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(true, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(true, deadlineSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(true, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(true, localSupervisions);
    SwClusterHandler_Fixture::willReturnCreateGlobalSupervision(true, globals);
    SwClusterHandler_Fixture::willReturnCreateRecoveryNotifications(true, notification);
    EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).Times(2).WillRepeatedly(Return(true));
    EXPECT_TRUE(swClusterHandler.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig));

    // Step 3
    EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfDaemon_p,
                checkForNewData(timers::mockReturnValueGetMonotonicSystemClock))
        .Times(2);
    EXPECT_CALL(*supervision::s_mockAlive_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockDeadline_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockLogical_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockLocal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockGlobal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(2);
    EXPECT_CALL(*recovery::s_mockNotification_p, cyclicTrigger()).Times(2);
    swClusterHandler.performCyclicTriggers(timers::mockReturnValueGetMonotonicSystemClock);

    // Step 4
    daemon::SwClusterHandler swClusterHandler2(std::move(swClusterHandler));

    // Step 5
    EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfDaemon_p,
                checkForNewData(timers::mockReturnValueGetMonotonicSystemClock))
        .Times(0);
    EXPECT_CALL(*supervision::s_mockAlive_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*supervision::s_mockDeadline_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*supervision::s_mockLogical_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*supervision::s_mockLocal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*supervision::s_mockGlobal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(0);
    EXPECT_CALL(*recovery::s_mockNotification_p, cyclicTrigger()).Times(0);
    swClusterHandler.performCyclicTriggers(timers::mockReturnValueGetMonotonicSystemClock);

    // Step 6
    EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfDaemon_p,
                checkForNewData(timers::mockReturnValueGetMonotonicSystemClock))
        .Times(2);
    EXPECT_CALL(*supervision::s_mockAlive_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockDeadline_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockLogical_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockLocal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockGlobal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(2);
    EXPECT_CALL(*recovery::s_mockNotification_p, cyclicTrigger()).Times(2);
    swClusterHandler2.performCyclicTriggers(timers::mockReturnValueGetMonotonicSystemClock);
}

/// @page SwClusterHandlerTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`CheckTimeout_WhenNoRecoveryConfigured`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Expectations
/// ========= ============================================================== ==============================
///   Setup   Instantiate SwClusterHandler
///     1     Invoke hasRecoveryNotificationTimeout()                        Return: false
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(SwClusterHandler_Fixture, CheckTimeout_WhenNoRecoveryConfigured)
{
    // Setup
    daemon::SwClusterHandler swcl("phm_SWCluster");
    // Step 1
    ASSERT_FALSE(swcl.hasRecoveryNotificationTimeout());
}

/// @page SwClusterHandlerTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyRecoveryNotificationTimeout`
///
/// ========= ============================================================== ==========================================
/// Test Step Description                                                    Expectations
/// ========= ============================================================== ==========================================
///   Setup   | Create SwClusterHandler instance with:                       |
///           | - FC name: phm_SWCluster                                     |
///     1     | Construct workers with at least 2 recovery notifications     |
///     2     | Invoke hasRecoveryNotificationTimeout()                      | Return: false
///           | - Simulate that no notification has reached the timeout      |
///     3     | Invoke hasRecoveryNotificationTimeout()                      | Return: true
///           | - Simulate that one notification has reached the timeout     |
/// ========= ============================================================== ==========================================
///
/// @endverbatim
/// @}
TEST_F(SwClusterHandler_Fixture, VerifyRecoveryNotificationTimeout)
{
    // Setup
    daemon::SwClusterHandler swcl("phm_SWCluster");

    // Step 1
    flatcfg::FlatCfg flatcfg_p(flatbuffers::vrte::PHM{});
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createProcessStates(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisedEntityIfIpcs(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisedEntityIf(_, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisionCheckpoints(_, _, _))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createAliveSupervisions(_, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createDeadlineSupervisions(_, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLogicalSupervisions(_, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createGlobalSupervisions(_, _, _)).Times(1).WillOnce(Return(true));

    ara::core::Vector<recovery::Notification> notifications;
    notifications.emplace_back();
    notifications.emplace_back();
    bool ret = true;
    SwClusterHandler_Fixture::willReturnCreateRecoveryNotifications(ret, notifications);
    EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).Times(2).WillRepeatedly(Return(true));
    swcl.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);

    // Step 2
    EXPECT_CALL(*recovery::s_mockNotification_p, isFinalTimeoutStateReached)
        .WillOnce(Return(false))
        .WillOnce(Return(false));
    ASSERT_FALSE(swcl.hasRecoveryNotificationTimeout());

    // Step 3
    EXPECT_CALL(*recovery::s_mockNotification_p, isFinalTimeoutStateReached)
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    ASSERT_TRUE(swcl.hasRecoveryNotificationTimeout());
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();

    delete factory::s_mockFlatCfgFactory_p;
    delete ifappl::s_mockSupervisedEntityIfDaemon_p;
    delete ifexm::s_mockProcessState_p;
    delete recovery::s_mockNotification_p;
    delete supervision::s_mockGlobal_p;
    delete supervision::s_mockAlive_p;
    delete supervision::s_mockDeadline_p;
    delete supervision::s_mockLogical_p;
    delete supervision::s_mockLocal_p;

    return testResult;
}

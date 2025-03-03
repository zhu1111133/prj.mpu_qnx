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
#include "MockISafetyLogger.hpp"
#include "MockISupervision.hpp"
#include "MockLocal.hpp"
#include "MockLogical.hpp"
#include "MockNotification.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "MockProcessStateReader.hpp"
#include "MockRingBufferHelper.hpp"
#include "MockSharedMemory.hpp"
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
/// @brief Unit Test of SwClusterHandler class
///
/// @page SwClusterHandlerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SwClusterHandler Unit Test
///      :id: TS_CLASS_PHM-DAEMON
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_DAEMON
///
///      **Test Scope**
///
///          This unit test case is to verify the creation, deletion and usage of SwClusterHandler worker objects.
///
///      **Test Design**
///
///          Google test with mocked interfaces for SwClusterHandler class.
///
///      **Test cases**
///
///      .. doxygenpage:: SwClusterHandlerTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class SwClusterHandler_Fixture : public ::testing::Test
{
public:
    SwClusterHandler_Fixture()
    {
    }

    void SetUp()
    {
    }

    void TearDown()
    {
    }

    void willReturnCreateProcessStates(bool& f_returnVal, ara::core::Vector<ifexm::ProcessState>& f_processStates_r)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifexm::ProcessState can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createProcessStates(_, _))
            .Times(1)
            .WillOnce(
                Invoke([&f_returnVal, &f_processStates_r](ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates,
                                                          const ifexm::ProcessStateReader& lambdaProcessStateReader) {
                    static_cast<void>(lambdaProcessStateReader);
                    std::swap(lambdaProcessStates, f_processStates_r);
                    return f_returnVal;
                }));
    }

    void willReturnCreateSupervisedEntityIpcs(bool& f_returnVal, ara::core::Vector<ipc::SharedMemory>& f_sharedMemories)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ipc::SharedMemory can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisedEntityIfIpcs(_))
            .Times(1)
            .WillOnce(
                Invoke([&f_returnVal, &f_sharedMemories](ara::core::Vector<ipc::SharedMemory>& lambdaSharedMemories) {
                    std::swap(lambdaSharedMemories, f_sharedMemories);
                    return f_returnVal;
                }));
    }

    void willReturnCreateSupervisedEntityInterfaces(bool& f_returnVal,
                                                    ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::SupervisedEntityIfDaemon can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisedEntityIf(_, _, _))
            .Times(1)
            .WillOnce(Invoke(
                [&f_returnVal, &f_interfaces](ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& lambdaInterfaces,
                                              const ara::core::Vector<ipc::SharedMemory>& lambdaSharedMemories,
                                              const ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates) {
                    lambdaSharedMemories.size();
                    lambdaProcessStates.size();
                    std::swap(lambdaInterfaces, f_interfaces);
                    return f_returnVal;
                }));
    }

    void willReturnCreateSupervisionCheckpoints(bool& f_returnVal,
                                                ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisionCheckpoints(_, _))
            .Times(1)
            .WillOnce(Invoke([&f_returnVal, &f_checkpoints](
                                 ara::core::Vector<ifappl::CheckpointObserver>& lambdaCheckpoints,
                                 const ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& lambdaInterfaces) {
                lambdaInterfaces.size();
                std::swap(lambdaCheckpoints, f_checkpoints);
                return f_returnVal;
            }));
    }

    void willReturnCreateGlobalSupervision(bool& f_returnVal, ara::core::Vector<supervision::Global>& f_globals)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createGlobalSupervisions(_, _, _))
            .Times(1)
            .WillOnce(
                Invoke([&f_returnVal, &f_globals](ara::core::Vector<supervision::Global>& lambdaGlobals,
                                                  const ara::core::Vector<supervision::Local>& lambdaLocals,
                                                  const ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates) {
                    lambdaLocals.size();
                    lambdaProcessStates.size();
                    std::swap(lambdaGlobals, f_globals);
                    return f_returnVal;
                }));
    }

    void willReturnCreateAliveSupervision(bool& f_returnVal, ara::core::Vector<supervision::Alive>& f_Alive)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createAliveSupervisions(_, _, _))
            .Times(1)
            .WillOnce(Invoke(
                [&f_returnVal, &f_Alive](ara::core::Vector<supervision::Alive>& lambdaAlives,
                                         const ara::core::Vector<ifappl::CheckpointObserver>& lambdaCheckPointObserver,
                                         const ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates) {
                    lambdaCheckPointObserver.size();
                    lambdaProcessStates.size();
                    std::swap(lambdaAlives, f_Alive);
                    return f_returnVal;
                }));
    }

    void willReturnCreateDeadlineSupervision(bool& f_returnVal, ara::core::Vector<supervision::Deadline>& f_Deadline)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createDeadlineSupervisions(_, _, _))
            .Times(1)
            .WillOnce(Invoke([&f_returnVal, &f_Deadline](
                                 ara::core::Vector<supervision::Deadline>& lambdaDeadlines,
                                 const ara::core::Vector<ifappl::CheckpointObserver>& lambdaCheckPointObserver,
                                 const ara::core::Vector<ifexm::ProcessState>& lambdaProcessStates) {
                lambdaCheckPointObserver.size();
                lambdaProcessStates.size();
                std::swap(lambdaDeadlines, f_Deadline);
                return f_returnVal;
            }));
    }

    void willReturnCreateLogicalSupervision(bool& f_returnVal, ara::core::Vector<supervision::Logical>& f_logical_r)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLogicalSupervisions(_, _, _))
            .Times(1)
            .WillOnce(Invoke([&f_returnVal, &f_logical_r](
                                 ara::core::Vector<supervision::Logical>& f_lambdaLogicals_r,
                                 const ara::core::Vector<ifappl::CheckpointObserver>& /*lambdaCheckPointObserver*/,
                                 const ara::core::Vector<ifexm::ProcessState>& /*lambdaProcessStates*/) {
                std::swap(f_lambdaLogicals_r, f_logical_r);
                return f_returnVal;
            }));
    }

    void willReturnCreateLocalSupervision(bool& f_returnVal, ara::core::Vector<supervision::Local>& f_local_r)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but ifappl::CheckpointObserver can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _))
            .Times(1)
            .WillOnce(Invoke([&f_returnVal, &f_local_r](ara::core::Vector<supervision::Local>& f_lambdaLocals_r,
                                                        ara::core::Vector<supervision::Alive>& /*f_alive_r*/,
                                                        ara::core::Vector<supervision::Deadline>& /*f_deadline_r*/,
                                                        ara::core::Vector<supervision::Logical>& /*f_logical_r*/) {
                std::swap(f_lambdaLocals_r, f_local_r);
                return f_returnVal;
            }));
    }

    void willReturnCreateRecoveryNotifications(bool& f_returnVal,
                                               ara::core::Vector<recovery::Notification>& f_notification)
    {
        // EXPECT_CALL does only support copy for SetArgReferee but recovery::Notification can only be moved.
        // Therefore EXPECT_CALL in combination with lambda must be used.
        EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createRecoveryNotifications(_, _))
            .Times(1)
            .WillOnce(
                Invoke([&f_returnVal, &f_notification](ara::core::Vector<recovery::Notification>& lambdaNotification,
                                                       ara::core::Vector<supervision::Global>& lambdaGlobalSups) {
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
/// **Test case: Verify the specified behavior of the construction for the SwClusterHandler**
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Expected Result
/// ========= ============================================================== ==============================
///     1     Create an empty string name for SWCluster and instantiate
///           SwClusteRHandler                                                error [SWCluster name is empty]
///     2     Instantiate the swlcuterhandler with a string length > 0        success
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
/// **Test case: Verify construction and usage of worker objects**
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    ConstructWorkers()
/// ========= ============================================================== ==============================
///     1     Successful creation of workers                                 true
///     2     Abort creation of workers: init from flatcfgfactory fails      false
///     3     Abort creation of workers: creation of process states          false
///     4     Abort creation of workers: Creation of IPCs fails              false
///     5     Abort creation of workers: Creation of SupervisedEntity
///           Interfaces fails                                               false
///     6     Abort creation of workers: Creation of Checkpoints fails       false
///     7     Abort creation of workers: Creation of alive supervision
///           fails                                                          false
///     8     Abort creation of workers: Creation of deadline supervision
///           fails                                                          false
///     9     Abort creation of workers: Creation of logical supervision
///           fails                                                          false
///    10     Abort creation of workers: Creation of local supervision
///           fails                                                          false
///    11     Abort creation of workers: Creation of global supervision
///           fails                                                          false
///    12     Abort creation of workers: Initialization of
///           recoveryNotifications fails                                    false
/// ========= ============================================================== ==============================
///
///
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
    ara::core::Vector<ipc::SharedMemory> sharedMemories;
    sharedMemories.emplace_back("/phm_process1_instanceHash_prototype", 8);
    sharedMemories.emplace_back("/phm_process1_instanceHash_prototype", 8);
    // Interfaces
    ara::core::Vector<ifappl::SupervisedEntityIfDaemon> interfaces;
    ifappl::SupervisedEntityHeader someData;
    interfaces.emplace_back(&someData, "/phm_process1_instanceHash_prototype");
    interfaces.emplace_back(&someData, "/phm_process1_instanceHash_prototype");
    // Checkppints
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;
    checkpoints.emplace_back("CP1", 15);
    checkpoints.emplace_back("CP2", 25);
    checkpoints.emplace_back("CP3", 35);
    checkpoints.emplace_back("CP4", 45);
    checkpoints.emplace_back("CP5", 55);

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

    supervision::AliveSupervisionCfg aliveSupervisionCfg1(checkpoints.at(4), refFunctionGroupStatesIds);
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

    bool isSuccessProcState;
    bool isSuccessIpcs;
    bool isSuccessInterfaces;
    bool isSuccessCheckpoints;
    bool isSuccessGlobals;
    bool isSuccessRecoveryNotification;
    bool isSuccessAlive;
    bool isSuccessDeadline;
    bool isSuccessLogical;
    bool isSuccessLocal;

    // 1. Successful construction of worker objects
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    isSuccessRecoveryNotification = true;
    isSuccessAlive = true;
    isSuccessDeadline = true;
    isSuccessLogical = true;
    isSuccessLocal = true;
    timers::mockReturnValueGetMonotonicSystemClock = 10;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(isSuccessCheckpoints, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateRecoveryNotifications(isSuccessRecoveryNotification, notification);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(isSuccessLogical, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(isSuccessLocal, localSupervisions);
    SwClusterHandler_Fixture::willReturnCreateGlobalSupervision(isSuccessGlobals, globals);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(isSuccessAlive, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(isSuccessDeadline, deadlineSupervisions);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setState(_)).Times(2);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(_)).Times(2);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, setTimestamp(_)).Times(2);
    EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(2);

    daemon::SwClusterHandler swcl3("phm_SWCluster3");
    logCheck.capture();
    isSuccessCreateWorkers = swcl3.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"}});
    ASSERT_EQ(isSuccessCreateWorkers, true);

    // 2. Abort construction of worker objects: init from FlatCfgFactory fails
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    isSuccessRecoveryNotification = true;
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
    isSuccessProcState = false;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);

    daemon::SwClusterHandler swcl5("phm_SWCluster5");
    logCheck.capture();
    isSuccessCreateWorkers = swcl5.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 4. Abort construction of worker objects: Creation of IPCs fails
    isSuccessProcState = true;
    isSuccessIpcs = false;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);

    daemon::SwClusterHandler swcl6("phm_SWCluster6");
    logCheck.capture();
    isSuccessCreateWorkers = swcl6.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 5. Abort construction of worker objects: Creation of SupervisedEntity Interfaces fails
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = false;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);

    daemon::SwClusterHandler swcl7("phm_SWCluster7");
    logCheck.capture();
    isSuccessCreateWorkers = swcl7.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 6. Abort creation of workers: Creation of Checkpoints fails
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = false;
    isSuccessGlobals = true;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(isSuccessCheckpoints, checkpoints);

    daemon::SwClusterHandler swcl8("phm_SWCluster8");
    logCheck.capture();
    isSuccessCreateWorkers = swcl8.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 7. Abort creation of workers: Creation of Alive supervisions fails
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    isSuccessRecoveryNotification = true;
    isSuccessAlive = false;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(isSuccessCheckpoints, checkpoints);

    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(isSuccessAlive, aliveSupervisions);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createDeadlineSupervisions(_, _, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLogicalSupervisions(_, _, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _)).Times(0);

    daemon::SwClusterHandler swcl9("phm_SWCluster9");
    logCheck.capture();
    isSuccessCreateWorkers = swcl9.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 8. Abort creation of workers: Creation of Deadline supervisions fails
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    isSuccessRecoveryNotification = true;
    isSuccessAlive = true;
    isSuccessDeadline = false;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(isSuccessCheckpoints, checkpoints);

    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(isSuccessAlive, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(isSuccessDeadline, deadlineSupervisions);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLogicalSupervisions(_, _, _)).Times(0);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _)).Times(0);

    daemon::SwClusterHandler swcl10("phm_SWCluster10");
    logCheck.capture();
    isSuccessCreateWorkers = swcl10.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 9. Abort creation of workers: Creation of Logical supervisions fails
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    isSuccessRecoveryNotification = true;
    isSuccessAlive = true;
    isSuccessDeadline = true;
    isSuccessLogical = false;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(isSuccessCheckpoints, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(isSuccessAlive, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(isSuccessDeadline, deadlineSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(isSuccessLogical, logicalSupervisions);
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _)).Times(0);

    daemon::SwClusterHandler swcl11("phm_SWCluster11");
    logCheck.capture();
    isSuccessCreateWorkers = swcl11.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 10. Abort creation of workers: Creation of Local supervisions fails
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    isSuccessRecoveryNotification = true;
    isSuccessAlive = true;
    isSuccessDeadline = true;
    isSuccessLogical = true;
    isSuccessLocal = false;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(isSuccessCheckpoints, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(isSuccessAlive, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(isSuccessDeadline, deadlineSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(isSuccessLogical, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(isSuccessLocal, localSupervisions);

    daemon::SwClusterHandler swcl12("phm_SWCluster12");
    logCheck.capture();
    isSuccessCreateWorkers = swcl12.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 11. Abort creation of workers: Creation of Global supervisions fails
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    isSuccessRecoveryNotification = true;
    isSuccessAlive = true;
    isSuccessDeadline = true;
    isSuccessLogical = true;
    isSuccessLocal = true;
    isSuccessGlobals = false;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(isSuccessCheckpoints, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(isSuccessAlive, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(isSuccessDeadline, deadlineSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(isSuccessLogical, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(isSuccessLocal, localSupervisions);
    SwClusterHandler_Fixture::willReturnCreateGlobalSupervision(isSuccessGlobals, globals);

    daemon::SwClusterHandler swcl13("phm_SWCluster13");
    logCheck.capture();
    isSuccessCreateWorkers = swcl13.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    // 12. Abort creation of workers: Initialization of recoveryNotifications fails
    notification.emplace_back(recoveryNotificationCfg);
    notification.emplace_back(recoveryNotificationCfg);
    isSuccessProcState = true;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    isSuccessRecoveryNotification = true;
    isSuccessAlive = true;
    isSuccessDeadline = true;
    isSuccessLogical = true;
    isSuccessLocal = true;
    timers::mockReturnValueGetMonotonicSystemClock = 10;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateProcessStates(isSuccessProcState, processStates);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(isSuccessCheckpoints, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateRecoveryNotifications(isSuccessRecoveryNotification, notification);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(isSuccessLogical, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(isSuccessLocal, localSupervisions);
    SwClusterHandler_Fixture::willReturnCreateGlobalSupervision(isSuccessGlobals, globals);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(isSuccessAlive, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(isSuccessDeadline, deadlineSupervisions);
    EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).Times(1).WillOnce(Return(false));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, pushData()).Times(0);

    daemon::SwClusterHandler swcl14("phm_SWCluster14");
    logCheck.capture();
    isSuccessCreateWorkers = swcl14.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"},
                                   {"ERROR", "Software Cluster Handler", "unable to construct"}});
    ASSERT_EQ(isSuccessCreateWorkers, false);

    EXPECT_CALL(*ipc::s_mockSharedMemory_p, destroy()).Times(2).WillRepeatedly(Return(true));
}
/// @page SwClusterHandlerTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify cyclic execution triggers**
///
/// ========= ============================================================== ================================
/// Test Step Description                                                    performCyclicTriggers(timestamp)
/// ========= ============================================================== ================================
///     1     Cyclic triggers for evaluation of data (timestamp > 0)          Calls to objects are done
/// ========= ============================================================== ================================
///
/// @endverbatim
/// @}
TEST_F(SwClusterHandler_Fixture, VerifyCyclicTriggers)
{
    flatcfg::FlatCfg flatcfg_p(flatbuffers::vrte::PHM{});
    bool isSuccessCreateWorkers = false;
    bool isSuccessIpcs;
    bool isSuccessInterfaces;
    bool isSuccessCheckpoints;
    bool isSuccessGlobals;
    bool isSuccessRecoveryNotification;
    bool isSuccessAlive;
    bool isSuccessDeadline;
    bool isSuccessLogical;
    bool isSuccessLocal;

    // 1. Cyclic trigger: evaluation of globalsupervisions , recovery notification cyclic trigger invocation

    // IPCs
    ara::core::Vector<ipc::SharedMemory> sharedMemories;
    sharedMemories.emplace_back("/phm_process1_instanceHash_prototype", 8);
    sharedMemories.emplace_back("/phm_process1_instanceHash_prototype", 8);
    // Interfaces
    ara::core::Vector<ifappl::SupervisedEntityIfDaemon> interfaces;
    ifappl::SupervisedEntityHeader someData;
    interfaces.emplace_back(&someData, "/phm_process1_instanceHash_prototype");
    interfaces.emplace_back(&someData, "/phm_process1_instanceHash_prototype");
    // Checkpoints
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;
    checkpoints.emplace_back("CP1", 15);
    checkpoints.emplace_back("CP2", 25);
    checkpoints.emplace_back("CP3", 35);
    checkpoints.emplace_back("CP4", 45);
    checkpoints.emplace_back("CP5", 55);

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

    supervision::AliveSupervisionCfg aliveSupervisionCfg1(checkpoints.at(4), refFunctionGroupStatesIds);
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

    timers::mockReturnValueGetMonotonicSystemClock = 0x12345678U;
    isSuccessIpcs = true;
    isSuccessInterfaces = true;
    isSuccessCheckpoints = true;
    isSuccessGlobals = true;
    isSuccessRecoveryNotification = true;
    isSuccessAlive = true;
    isSuccessDeadline = true;
    isSuccessLogical = true;
    isSuccessLocal = true;
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createProcessStates(_, _)).Times(1).WillOnce(Return(true));
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityIpcs(isSuccessIpcs, sharedMemories);
    SwClusterHandler_Fixture::willReturnCreateSupervisedEntityInterfaces(isSuccessInterfaces, interfaces);
    SwClusterHandler_Fixture::willReturnCreateSupervisionCheckpoints(isSuccessCheckpoints, checkpoints);
    SwClusterHandler_Fixture::willReturnCreateRecoveryNotifications(isSuccessRecoveryNotification, notification);
    SwClusterHandler_Fixture::willReturnCreateLogicalSupervision(isSuccessLogical, logicalSupervisions);
    SwClusterHandler_Fixture::willReturnCreateLocalSupervision(isSuccessLocal, localSupervisions);
    SwClusterHandler_Fixture::willReturnCreateGlobalSupervision(isSuccessGlobals, globals);
    SwClusterHandler_Fixture::willReturnCreateAliveSupervision(isSuccessAlive, aliveSupervisions);
    SwClusterHandler_Fixture::willReturnCreateDeadlineSupervision(isSuccessDeadline, deadlineSupervisions);
    EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfDaemon_p,
                checkForNewData(timers::mockReturnValueGetMonotonicSystemClock))
        .Times(2);
    EXPECT_CALL(*supervision::s_mockAlive_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockDeadline_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockLogical_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockLocal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(1);
    EXPECT_CALL(*supervision::s_mockGlobal_p, evaluate(timers::mockReturnValueGetMonotonicSystemClock)).Times(2);
    EXPECT_CALL(*recovery::s_mockNotification_p, cyclicTrigger()).Times(2);

    daemon::SwClusterHandler swcl10("phm_SWCluster10");
    logCheck.capture();
    isSuccessCreateWorkers = swcl10.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"}});
    ASSERT_EQ(isSuccessCreateWorkers, true);

    swcl10.performCyclicTriggers(timers::mockReturnValueGetMonotonicSystemClock);

    EXPECT_CALL(*ipc::s_mockSharedMemory_p, destroy()).Times(2).WillRepeatedly(Return(true));
}

/// @page SwClusterHandlerTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Reports no RecoveryNotification when there are no recovery notifications**
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Expectations
/// ========= ============================================================== ==============================
///   Setup   Instantiate SwClusterHandler
///     1     Invoke hasRecoveryNotificationTimeout()                           false
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(SwClusterHandler_Fixture, NoRecoveryNotificationTimeout_WhenNoRecoveryConfigured)
{
    // Setup
    daemon::SwClusterHandler swcl("phm_SWCluster");
    // Step 1
    ASSERT_FALSE(swcl.hasRecoveryNotificationTimeout());
}

/// @page SwClusterHandlerTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Reports a RecoveryNotification timeout when at least one notification experiences a timeout**
///
/// ========= ============================================================== ==========================================
/// Test Step Description                                                    Expectations
/// ========= ============================================================== ==========================================
///   Setup   Instantiate SwClusterHandler
///     1     Construct workers with 2 notifications,
///           one of which has a timeout
///     2     Verify that swcl reports a timeout                             hasRecoveryNotificationTimeout() == true
/// ========= ============================================================== ==========================================
///
/// @endverbatim
/// @}
TEST_F(SwClusterHandler_Fixture, ReturnsRecoveryNotificationTimeout)
{
    // Setup
    daemon::SwClusterHandler swcl("phm_SWCluster");
    flatcfg::FlatCfg flatcfg_p(flatbuffers::vrte::PHM{});
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, init(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createProcessStates(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisedEntityIfIpcs(_)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisedEntityIf(_, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createSupervisionCheckpoints(_, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createAliveSupervisions(_, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createDeadlineSupervisions(_, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLogicalSupervisions(_, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createLocalSupervisions(_, _, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*factory::s_mockFlatCfgFactory_p, createGlobalSupervisions(_, _, _)).Times(1).WillOnce(Return(true));

    // Step 1
    ara::core::Vector<recovery::Notification> notifications;
    notifications.emplace_back();
    notifications.emplace_back();
    bool ret = true;
    SwClusterHandler_Fixture::willReturnCreateRecoveryNotifications(ret, notifications);
    EXPECT_CALL(*recovery::s_mockNotification_p, initProxy()).Times(2).WillRepeatedly(Return(true));
    EXPECT_CALL(*recovery::s_mockNotification_p, isFinalTimeoutStateReached)
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    logCheck.capture();
    swcl.constructWorkers(flatcfg_p, processStateReader, defaultBufferConfig);
    logCheck.expectLogs(__LINE__, {{"INFO", "Software Cluster Handler", "starts constructing"}});

    // Step 2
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
    delete ipc::s_mockSharedMemory_p;
    delete recovery::s_mockNotification_p;
    delete supervision::s_mockGlobal_p;
    delete supervision::s_mockAlive_p;
    delete supervision::s_mockDeadline_p;
    delete supervision::s_mockLogical_p;
    delete supervision::s_mockLocal_p;

    return testResult;
}

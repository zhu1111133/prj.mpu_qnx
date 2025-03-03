//===============================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------
// Copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================

#include <cmath>

// This is a standard header file required to utilize gtest and gmock features.
#include "gmock/gmock.h"
#include "gtest/gtest.h"

#define private public

// Include header for unit under test
#include "MockAlive.hpp"
#include "MockCheckpointObserver.hpp"
#include "MockDeadline.hpp"
#include "MockGlobal.hpp"
#include "MockICheckpointSupervision.hpp"
#include "MockISupervision.hpp"
#include "MockLocal.hpp"
#include "MockLogical.hpp"
#include "MockNotification.hpp"
#include "MockPhmFlatBuffer.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessDataBaseClient.hpp"
#include "MockProcessState.hpp"
#include "MockProcessStateReader.hpp"
#include "MockProcessStateTracker.hpp"
#include "MockSupervisedEntityIfDaemon.hpp"
#include "MockTimeConversion.hpp"
#include "bosch/vrte/saf/factory/FlatCfgFactory.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "libcpp/MockNewDeleteOperators.hpp"
#include "mock_flatcfg.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::An;
using ::testing::ElementsAre;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::IsEmpty;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::Sequence;
using ::testing::SizeIs;

bool PHMFlatBuffer::s_mockFlagValidPhmEcuCfg;
PHMFlatBuffer::PHMEcuCfg* PHMFlatBuffer::s_mockValidPhmEcuCfg_p;

constexpr mode_t targetPermission = 304U;  // octal: 0460

namespace tests
{
namespace unittests
{

using ProcIdResult = ara::core::Result<int16_t>;
using FuncGroupIdResult = ara::core::Result<ara::core::Vector<int16_t>>;

// clang-format off
/// @brief Unit Test of FlatCfgFactory class
///
/// @page FlatCfgFactoryUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FlatCfgFactory_UT
///      :id: TS_UT_FACTORY-FLATCFGFACTORY
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_FACTORY,
///              DD_IPC_PERMISSION
///      :tags:
///        test_req_based,
///        test_fault_inj,
///        test_equi_class,
///        test_interface,
///        test_boundary,
///        test_SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036,
///        test_SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of FlatCfgFactory class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FlatCfgFactory class.
///          A modified flatbuffer generated header is available at "mocks_flatcfg/flatc/phm_flatcfg_generated.h"
///          and used for testing. The major modifications are : The final qualifier is removed. The flatbuffer vector
///          and flatbuffer string are replaced with equivalent ara::core types.
///
///      **Test Method Rationales**
///
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | Method                         | Test Method     | Details                                                               | Test case reference                                                                |
///        +================================+=================+=======================================================================+====================================================================================+
///        | constructor()                  | Interface       | | - success                                                           | | `VerifyInit`_ (also every other test)                                            |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | init()                         | Interface,      | | - success                                                           | | `VerifyInit`_                                                                    |
///        |                                | Equivalence,    | | - failure                                                           | |                                                                                  |
///        |                                | Fault Inj.      | |   - Invalid load of swcluster                                       | | `VerifyInit`_                                                                    |
///        |                                |                 | |   - flatbuffer is invalid                                           | | `VerifyInit`_                                                                    |
///        |                                |                 | |   - DatabaseClient initialization failed                            | | `VerifyInit`_                                                                    |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createProcessStates            | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |   - process count [1...MAX*]                                        | |                                                                                  |
///        |                                | Boundary,       | |     - 0 processes (Process() returns empty list)                    | | `VerifyCreateProcessStatesTestSet9`_                                             |
///        |                                | Fault Inj.      | |     - >= 1 processes                                                | | `VerifyCreateProcessStatesTestSet0`_                                             |
///        |                                |                 | |   - process types: [REGULAR, STM], [EXM]                            | |                                                                                  |
///        |                                |                 | |     - REGULAR                                                       | | `VerifyCreateProcessStatesTestSet0`_                                             |
///        |                                |                 | |     - STM                                                           | | `VerifyCreateProcessStatesTestSet0`_                                             |
///        |                                |                 | |     - EXM                                                           | | `VerifyCreateProcessStatesTestSet0`_                                             |
///        |                                |                 | |   - configured FG states & process exec errors\*\*: [1...MAX*]      | | `VerifyCreateProcessStatesTestSet0`_                                             |
///        |                                |                 | |     - >= 1 FG state and Process Execution error                     | | `VerifyCreateProcessStatesTestSet0`_                                             |
///        |                                |                 | | - failures                                                          | |                                                                                  |
///        |                                |                 | |   - Process() returns nullptr                                       | | `VerifyCreateProcessStatesTestSet3`_                                             |
///        |                                |                 | |   - ProcessStateReader::registerProcessState failed                 | | `VerifyCreateProcessStatesTestSet2`_                                             |
///        |                                |                 | |   - memory exception (std::bad_alloc)                               | | `VerifyCreateProcessStatesTestSet4`_                                             |
///        |                                |                 | |   - ProcessDataBase returns error for GetIdByProcess                | | `VerifyCreateProcessStatesTestSet5`_                                             |
///        |                                |                 | |                                                                     | | `VerifyCreateProcessStatesTestSet6`_                                             |
///        |                                |                 | |   - ProcessDataBase returns error for                               | | `VerifyCreateProcessStatesTestSet7`_                                             |
///        |                                |                 | |     GetFunctionGroupStateIdsByNames                                 | | `VerifyCreateProcessStatesTestSet8`_                                             |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createSupervisedEntityIfIpcs   | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |   - Configured SEs: [0...MAX*]                                      | |                                                                                  |
///        |                                | Boundary,       | |     - 0 SE (PhmSupervisedEntityInterface() returns empty list)      | | `ValidateCreateSupervisedEntityIfIpcs`_                                          |
///        |                                | Fault Inj.      | |     - >= 1 SE                                                       | | `ValidateCreateSupervisedEntityIfIpcs`_                                          |
///        |                                |                 | | - failed                                                            | |                                                                                  |
///        |                                |                 | |   - IPC init fails                                                  | | `ValidateCreateSupervisedEntityIfIpcs`_                                          |
///        |                                |                 | |   - PhmSupervisionCheckpoint() returns nullptr                      | | `ValidateCreateSupervisedEntityIfIpcs`_                                          |
///        |                                |                 | |   - memory exception (std::bad_alloc)                               | | `ValidateCreateSupervisedEntityIfIpcs`_                                          |
///        |                                |                 | |   - PhmSupervisedEntityInterface() returns nullptr                  | | `ValidateCreateSupervisedEntityIfIpcs`_                                          |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createSupervisedEntityIf       | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |   - Configured SEs: [0...MAX*]                                      | |                                                                                  |
///        |                                | Boundary,       | |     - 0 SE (empty list of interface ipcs)                           | | `ValidateCreateSupervisedEntityIf`_                                              |
///        |                                | Fault Inj.      | |     - >= 1 SE                                                       | | `ValidateCreateSupervisedEntityIf`_                                              |
///        |                                |                 | | - failures                                                          | |                                                                                  |
///        |                                |                 | |   - Exception during SE construction (e.g. std::bad_alloc)          | | `ValidateCreateSupervisedEntityIf`_                                              |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createSupervisionCheckpoints   | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |   - Configured checkpoints: [0...MAX*]                              | |                                                                                  |
///        |                                | Boundary,       | |     - 0 checkpoints (PhmSupervisionCheckpoint() returns empty list) | | `VerifyCreateSupervisionCheckpoints`_                                            |
///        |                                | Fault Inj.      | |     - >= 1 checkpoints                                              | | `VerifyCreateSupervisionCheckpoints`_                                            |
///        |                                |                 | | - failures                                                          | |                                                                                  |
///        |                                |                 | |   - PhmSupervisionCheckpoint() returns a nullptr                    | | `VerifyCreateSupervisionCheckpoints`_                                            |
///        |                                |                 | |   - memory exception (std::bad_alloc)                               | | `VerifyCreateSupervisionCheckpoints`_                                            |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createAliveSupervisions        | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |   - Configured Alive Supervisions: [0...MAX*]                       | |                                                                                  |
///        |                                | Boundary,       | |     - 0 Alive Supervisions                                          | |                                                                                  |
///        |                                | Fault Inj.      | |       - PhmAliveSupervision() returns nullptr                       | | `VerifyCreateNoAliveSupervision`_                                                |
///        |                                |                 | |       - PhmAliveSupervision() returns empty list                    | | `VerifyCreateNoAliveSupervision`_                                                |
///        |                                |                 | |     - >= 1 Alive Supervisions                                       | | `VerifySuccessfulCreationOfAliveSupervisions`_                                   |
///        |                                |                 | |   - Configured FG states\*\*: [1..MAX*]                             | |                                                                                  |
///        |                                |                 | |     - >= 1 FG states                                                | | `VerifySuccessfulCreationOfAliveSupervisions`_                                   |
///        |                                |                 | | - failures                                                          | |                                                                                  |
///        |                                |                 | |   - ProcessDataBase returns error for                               | | `VerifyCreateAliveSupervisionsFGError`_                                          |
///        |                                |                 | |     GetFunctionGroupStateIdsByNames                                 | |                                                                                  |
///        |                                |                 | |   - memory exception (std::bad_alloc)                               | | `VerifyCreateAliveSupervisionOutOfMemory`_                                       |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createDeadlineSupervisions     | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |   - Configured Deadline Supervisions: [0...MAX*]                    | |                                                                                  |
///        |                                | Boundary,       | |     - 0 Deadline Supervisions                                       | |                                                                                  |
///        |                                | Fault Inj.      | |       - PhmDeadlineSupervision() returns nullptr                    | | `VerifyCreateDeadlineSupervisions`_                                              |
///        |                                |                 | |       - PhmDeadlineSupervision() returns empty list                 | | `VerifyCreateDeadlineSupervisions`_                                              |
///        |                                |                 | |     - >= 1 Deadline Supervisions                                    | | `VerifyCreateDeadlineSupervisions`_                                              |
///        |                                |                 | |   - min deadline check [Disabled], [Enabled]                        | |                                                                                  |
///        |                                |                 | |     - Enabled                                                       | | `VerifyCreateDeadlineSupervisions`_                                              |
///        |                                |                 | |     - Disabled                                                      | | `VerifyCreateDeadlineSupervisions`_                                              |
///        |                                |                 | |   - max deadline check [Disabled], [Enabled]                        | |                                                                                  |
///        |                                |                 | |     - Enabled                                                       | | `VerifyCreateDeadlineSupervisions`_                                              |
///        |                                |                 | |     - Disabled                                                      | | `VerifyCreateDeadlineSupervisions`_                                              |
///        |                                |                 | |   - Configured FG states\*\*: [1..MAX*]                             | |                                                                                  |
///        |                                |                 | |     - >= 1 FG states                                                | | `VerifyCreateDeadlineSupervisions`_                                              |
///        |                                |                 | | - failures                                                          | |                                                                                  |
///        |                                |                 | |   - ProcessDataBase returns error for                               | | `VerifyCreateDeadlineSupervisionsInvalidFunctionGroupId`_                        |
///        |                                |                 | |     GetFunctionGroupStateIdsByNames                                 | |                                                                                  |
///        |                                |                 | |   - memory exception (std::bad_alloc)                               | | `VerifyCreateDeadlineSupervisions`_                                              |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createLogicalSupervisions      | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |   - Configured Logical Supervisions: [0...MAX*]                     | |                                                                                  |
///        |                                | Boundary,       | |     - 0 Logical Supervisions                                        | |                                                                                  |
///        |                                | Fault Inj.      | |       - PhmLogicalSupervision() returns nullptr                     | | `createLogicalSupervisions_NoSupervisionConfigured_Nullptr`_                     |
///        |                                |                 | |       - PhmLogicalSupervision() returns empty list                  | | `createLogicalSupervisions_NoSupervisionConfigured_EmptyList`_                   |
///        |                                |                 | |     - >=1 Logical Supervisions                                      | | `createLogicalSupervisions_SingleSupervisionAllContainersWithMultipleElements`_  |
///        |                                |                 | |   - Configured FG states\*\*: [1..MAX*]                             | |                                                                                  |
///        |                                |                 | |     - >= 1 FG states                                                | | `createLogicalSupervisions_SingleSupervisionAllContainersWithMultipleElements`_  |
///        |                                |                 | |   - Checkpoint Graph                                                | |                                                                                  |
///        |                                |                 | |     - >=1 Initial checkpoints                                       | | `createLogicalSupervisions_SingleSupervisionAllContainersWithMultipleElements`_  |
///        |                                |                 | |     - >=1 Initial final checkpoints                                 | | `createLogicalSupervisions_SingleSupervisionAllContainersWithMultipleElements`_  |
///        |                                |                 | |     - >=1 graph transitions                                         | | `createLogicalSupervisions_SingleSupervisionAllContainersWithMultipleElements`_  |
///        |                                |                 | |     (0 nodes not possible due to mandatory configuration)           | |                                                                                  |
///        |                                |                 | | - failures                                                          | |                                                                                  |
///        |                                |                 | |   - ProcessDataBase returns error for                               | | `createLogicalSupervisionsInvalidFunctionGroupId`_                               |
///        |                                |                 | |     GetFunctionGroupStateIdsByNames                                 | |                                                                                  |
///        |                                |                 | |   - memory exception (std::bad_alloc)                               | | `createLogicalSupervisions_CatchException`_                                      |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createLocalSupervisions        | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |   - Configured Local Supervisions: [0...MAX*]                       | |                                                                                  |
///        |                                | Boundary,       | |     - 0 Local Supervisions (PhmLocalSupervision() is empty list)    | | `VerifyCreateLocalSupervisions`_                                                 |
///        |                                | Fault Inj.      | |     - >=1 Local Supervisions                                        | | `VerifyCreateLocalSupervisions`_                                                 |
///        |                                |                 | |   - Alive Supervisions: [0...MAX*]                                  | |                                                                                  |
///        |                                |                 | |     - 0 Alive Supervisions                                          | | `VerifyCreateLocalSupervisions`_                                                 |
///        |                                |                 | |     - >= 1 Alive Supervisions                                       | | `VerifyCreateLocalSupervisions`_                                                 |
///        |                                |                 | |   - Deadline Supervisions: [0...MAX*]                               | |                                                                                  |
///        |                                |                 | |     - 0 Deadline Supervisions                                       | | `VerifyCreateLocalSupervisions`_                                                 |
///        |                                |                 | |     - >= 1 Deadline Supervisions                                    | | `VerifyCreateLocalSupervisions`_                                                 |
///        |                                |                 | |   - Logical Supervisions: [0...MAX*]                                | |                                                                                  |
///        |                                |                 | |     - 0 Logical Supervisions                                        | | `VerifyCreateLocalSupervisions`_                                                 |
///        |                                |                 | |     - >= 1 Logical Supervisions                                     | | `VerifyCreateLocalSupervisions`_                                                 |
///        |                                |                 | | - failures                                                          | |                                                                                  |
///        |                                |                 | |   - memory exception (std::bad_alloc)                               | | `VerifyCreateLocalSupervisions`_                                                 |
///        |                                |                 | |   - PhmLocalSupervision() returns nullptr                           | | `VerifyCreateLocalSupervisions`_                                                 |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createGlobalSupervisions       | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |   - Configured Global Supervisions: [0...MAX*]                      | |                                                                                  |
///        |                                | Boundary,       | |     - 0 Global Supervisions (PhmGlobalSupervision() is empty list)  | | `VerifyCreateGlobalSupervisions`_                                                |
///        |                                | Fault Inj.      | |     - >= 1 Global Supervisions                                      | | `VerifyCreateGlobalSupervisions`_                                                |
///        |                                |                 | |   - Configured FG states\*\*: [1..MAX*]                             | |                                                                                  |
///        |                                |                 | |     - >= 1 FG states                                                | | `VerifyCreateGlobalSupervisions`_                                                |
///        |                                |                 | |   - expiredSupervisionTolerance: [0...INF]                          | |                                                                                  |
///        |                                |                 | |     - 0ms tolerance                                                 | | `VerifyCreateGlobalSupervisions`_                                                |
///        |                                |                 | |     - >= 1ms tolerance                                              | | `VerifyCreateGlobalSupervisions`_                                                |
///        |                                |                 | |     - >= INFms tolerance                                            | | `VerifyCreateGlobalSupervisions`_                                                |
///        |                                |                 | |   - Local Supervisions: [1...MAX*]                                  | |                                                                                  |
///        |                                |                 | |     - >= 1 Local Supervisions                                       | | `VerifyCreateGlobalSupervisions`_                                                |
///        |                                |                 | |       (0 Locals not possible, Global cannot exist without Local)    | |                                                                                  |
///        |                                |                 | |   - Processes: [1...MAX*]                                           | |                                                                                  |
///        |                                |                 | |     - >= 1 Process                                                  | | `VerifyCreateGlobalSupervisions`_                                                |
///        |                                |                 | |       (0 not possible, as process is mandatory configuration)       | |                                                                                  |
///        |                                |                 | | - failures                                                          | |                                                                                  |
///        |                                |                 | |   - ProcessDataBase returns error for                               | | `VerifyCreateGlobalSupervisionsInvalidFunctionGroupId`_                          |
///        |                                |                 | |     GetFunctionGroupStateIdsByNames                                 | |                                                                                  |
///        |                                |                 | |   - memory exception (std::bad_alloc)                               | | `VerifyCreateGlobalSupervisions`_                                                |
///        |                                |                 | |   - PhmGlobalSupervision() returns nullptr                          | | `VerifyCreateGlobalSupervisions`_                                                |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///        | createRecoveryNotifications    | Interface,      | | - success                                                           | |                                                                                  |
///        |                                | Equivalence,    | |  - Configured Recovery Notifications: [0...MAX*]                    | |                                                                                  |
///        |                                | Boundary,       | |    - 0 Recovery Notifications                                       | |                                                                                  |
///        |                                | Fault Inj.      | |      - PhmRecoveryNotification() returns empty list                 | | `VerifyCreateRecoveryNotifications`_                                             |
///        |                                |                 | |      - PhmRecoveryNotification() returns nullptr                    | | `VerifyCreateRecoveryNotifications`_                                             |
///        |                                |                 | |    - >= 1 Recovery Notifications                                    | | `VerifyCreateRecoveryNotifications`_                                             |
///        |                                |                 | |  - Should fire watchdog: [true], [false]                            | |                                                                                  |
///        |                                |                 | |    - fires watchdog                                                 | | `VerifyCreateRecoveryNotificationsForWatchdogFiring`_                            |
///        |                                |                 | |    - does not fire watchdog                                         | | `VerifyCreateRecoveryNotifications`_                                             |
///        |                                |                 | | - failures                                                          | |                                                                                  |
///        |                                |                 | |   - memory exception (std::bad_alloc)                               | | `VerifyCreateRecoveryNotifications`_                                             |
///        +--------------------------------+-----------------+-----------------------------------------------------------------------+------------------------------------------------------------------------------------+
///
///        \* There is no maximum other than the datatype restrictions. The practical maximum value depends on the available memory of the machine.
///
///        \*\* Configuration of 0 FG states is not allowed, as it is a mandatory configuration.
///
///        Boundary values of configuration parameters that have no influence on the control flow in FlatCfgFactory are not tested here. Those are values would only be forwarded to a mock on UT level and thus yields no benefit.
///        Instead, such values will be tested in :need:`TS_CT_FACTORY` without mocks. Example: Alive Supervision configuration values, like alive reference cycle.
///
///        Requirements-based testing:
///
///         - :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`: Usage of ProcessDataBaseClient is mocked and failure case is tested.
///           Negative result from the factory method will eventually lead to phm daemon termination.
///         - :need:`SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036`: ProcessDataBaseClient is mocked and initialization failure is tested.
///           Negative result from the factory initialization will eventually lead to phm daemon termination.
///
///      **Test cases**
///
///      .. doxygenpage:: FlatCfgFactoryUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format off

class FlatCfgFactory_UT : public ::testing::Test
{
public:
    FlatCfgFactory_UT()
    {
    }
    void SetUp() override
    {
        mockFlatCfgPtr = new MockFlatCfg();
    }
    void TearDown() override
    {
        s_mockNewfailNewOperation = false;
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(mockFlatCfgPtr));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockProcess_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockPhmProcessExecutionError_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifappl::s_mockSupervisedEntityIfDaemon_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockISupervision_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_MockPhmLocalSupervision_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_MockPhmRefDeadlineSupervision_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_MockPhmRefLogicalSupervision_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_MockPhmRefAliveSupervision_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockAlive_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockLocal_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockLogical_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockGraphElement_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockGlobal_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessState_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessStateReader_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(recovery::s_mockNotification_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_mockTimeConversion_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(exm::psc::s_mockProcessDataBaseClient_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockValidPhmEcuCfg_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockPHMEcuCfg_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p));
        delete mockFlatCfgPtr;
    }
    ~FlatCfgFactory_UT()
    {
    }

    /// @brief Creates an initialized FlatCfgFactory instance
    /// @param[in] swClusterName The software cluster name
    /// @return FlatCfgFactory instance
    std::unique_ptr<factory::FlatCfgFactory> createInitializedFactory(
        const factory::MachineConfigFactory::SupervisionBufferConfig& config =
            factory::MachineConfigFactory::SupervisionBufferConfig{},
        const ara::core::String& swClusterName = "phm_SWcluster")
    {
        ara::core::Result<std::shared_ptr<void>> result(std::shared_ptr<int>(new int()));
        PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
        EXPECT_CALL(*mockFlatCfgPtr, load(swClusterName)).WillOnce(Return(result));
        ara::core::Result<void> resultSuccess;
        EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, Init()).Times(1).WillOnce(Return(resultSuccess));

        auto phmFlatCfgFactory = std::make_unique<factory::FlatCfgFactory>(config);
        EXPECT_EQ(phmFlatCfgFactory->init(*mockFlatCfgPtr, swClusterName), true);
        return phmFlatCfgFactory;
    }

    struct CheckpointConfig
    {
        uint32_t id;
        const char* name_p;
        const char* processName_p;
        uint32_t interfaceId;
        const char* prototypeName_p;
    };

    const factory::MachineConfigFactory::SupervisionBufferConfig defaultBufferConfig{};
    ifexm::ProcessStateReader processStateReader;
    test::LogCheck logCheck;
};

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify initialization of flatcfgfactory**
///
/// _`VerifyInit`
/// :need:`SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036`
///
/// ========= ==================================================================== ==============================
/// Test Step Description                                                           init()
/// ========= ==================================================================== ==============================
///     1     | Valid load of swcluster and flatbuffer, compatible version,        success
///           | trigger successful DataBase Client initialization
///     2     | Invalid load of swcluster (e.g. incompatible version)              failure, Error log is obtained
///     3     | Valid load of swcluster but flatbuffer is invalid                  failure, Error log is obtained
///     4     | Valid load of swcluster and flatbuffer, compatible version,        failure, Error log is obtained
///           | trigger failed DataBase Client initialization
/// ========= ==================================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, VerifyInit)
{
    ara::core::String swClusterName = "phm_SWcluster";

    // 1
    ara::core::Result<std::shared_ptr<void>> result1(std::shared_ptr<int>(new int()));
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
    EXPECT_CALL(*mockFlatCfgPtr, load(swClusterName)).WillOnce(Return(result1));

    ara::core::Result<void> resultSuccess;
    EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, Init()).Times(1).WillOnce(Return(resultSuccess));

    factory::FlatCfgFactory phmFlatCfgFactory1(defaultBufferConfig);
    EXPECT_EQ(phmFlatCfgFactory1.init(*mockFlatCfgPtr, swClusterName), true);

    // 2
    ara::core::Result<std::shared_ptr<void>> result2(std::shared_ptr<int>(nullptr));
    result2.EmplaceError(ara::core::CoreErrc::kInvalidArgument);
    EXPECT_CALL(*mockFlatCfgPtr, load(swClusterName)).WillOnce(Return(result2));

    factory::FlatCfgFactory phmFlatCfgFactory2(defaultBufferConfig);
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory2.init(*mockFlatCfgPtr, swClusterName), false);
    logCheck.expectLog(__LINE__, {"ERROR", "Loading Software Cluster", "failed with error"}, true /*permissive*/);

    // 3
    ara::core::Result<std::shared_ptr<void>> result3(std::shared_ptr<int>(new int()));
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = false;
    EXPECT_CALL(*mockFlatCfgPtr, load(swClusterName)).WillOnce(Return(result3));

    factory::FlatCfgFactory phmFlatCfgFactory3(defaultBufferConfig);
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory3.init(*mockFlatCfgPtr, swClusterName), false);
    logCheck.expectLog(__LINE__, {"ERROR", "Reading PHM configuration from FlatCfg failed"}, true /*permissive*/);

    // 4
    PHMFlatBuffer::s_mockFlagValidPhmEcuCfg = true;
    EXPECT_CALL(*mockFlatCfgPtr, load(swClusterName)).WillOnce(Return(result1));

    ara::core::Result<void> resultError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, Init()).Times(1).WillOnce(Return(resultError));

    factory::FlatCfgFactory phmFlatCfgFactory6(defaultBufferConfig);
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory6.init(*mockFlatCfgPtr, swClusterName), false);
    logCheck.expectLog(__LINE__, {"ERROR", "Failed with initialization error"}, true /*permissive*/);
}

// Test cluster structure
struct ProcessCreation
{
    ara::core::String testCaseName{"ProcessCreationDefault"};
    // Inputs
    ara::core::Vector<PHMFlatBuffer::Process*> configuredProcesses{};
    ara::core::Vector<PHMFlatBuffer::Process*>* configuredProcesses_p{&configuredProcesses};
    ara::core::Vector<ara::core::String> processNamesStep1{};
    ara::core::Vector<PHMFlatBuffer::ProcessType> processTypes{};
    ara::core::Vector<ara::core::String> processPaths{};
    ara::core::Vector<ara::core::Result<int16_t>> processIds{};
    ara::core::Vector<bool> processRegisterStatus{};
    ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*> funcGroupStates{};
    ara::core::Vector<ara::core::String> funcGroupPaths{};
    ara::core::Vector<ara::core::Result<ara::core::Vector<int16_t>>> funcGroupIdsTable{};
    ara::core::Vector<PHMFlatBuffer::PhmProcessExecutionError*> processExecutionErrors{};
    ara::core::Vector<PHMFlatBuffer::PhmProcessExecutionError*>* processExecutionErrors_p{&processExecutionErrors};
    ara::core::Vector<int64_t> processExecutionErrorValues{};
    uint16_t numExmProcsSuccessful{0};
    ara::core::Vector<ara::core::String> processNamesStep2{};
    ara::core::Vector<int16_t> processIdsDeregister{};
    bool mockFailNewOper{false};
    size_t mockFailAllocSize{0U};

    // Outputs
    bool isSuccess{false};
    ara::core::Vector<ara::core::Vector<std::string>> expectedLogs{};
    size_t numProcess{0U};
};

class ProcessCreation_Parameterized : public FlatCfgFactory_UT, public ::testing::WithParamInterface<ProcessCreation>
{
};

ara::core::Vector<ProcessCreation> processTestCluster(10);

auto getProcessCreationTestCluster()
{
    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify creation of Process States with exm process**
    ///
    /// _`VerifyCreateProcessStatesTestSet0`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object
    ///           | Simulate config for supervised Processes                      | success: 3 ProcessStates
    ///           | Process 1 : "RegularProcess1"                                 | All processes are registered.
    ///           |   - FG State "Package/Package/MachineFG/Startup
    ///           |   - Process Execution Error: 0
    ///           | Process 2 : "EXMProcess"
    ///           |   - FG State "Package/Package/MachineFG/Startup
    ///           |   - Process Execution Error: 0
    ///           | Process 3 : "STMProcess"
    ///           |   - FG State "Package/Package/MachineFG/Startup
    ///           |   - Process Execution Error: 0
    ///           | Trigger successful registration for all 3 processes.
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(0).testCaseName = "SuccessfulConstructionWithExmProcess";
    // Inputs
    processTestCluster.at(0).configuredProcesses = {PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p,
                                                    PHMFlatBuffer::s_mockProcess_p};
    processTestCluster.at(0).processNamesStep1 = {"RegularProcess1", "EXMProcess", "STMProcess"};
    processTestCluster.at(0).processTypes = {PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS,
                                             PHMFlatBuffer::ProcessType::ProcessType_EXM_PROCESS,
                                             PHMFlatBuffer::ProcessType::ProcessType_STM_PROCESS};
    processTestCluster.at(0).processPaths = {"Package/SubPackage/RegularProcess1", "Package/SubPackage/STMProcess"};
    processTestCluster.at(0).processIds = {INT16_MIN, 100};
    processTestCluster.at(0).processRegisterStatus = {true, true};
    processTestCluster.at(0).funcGroupStates = {PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    processTestCluster.at(0).funcGroupPaths = {"Package/Package/MachineFG/Startup", "Package/Package/MachineFG/Startup",
                                               "Package/Package/MachineFG/Startup"};
    processTestCluster.at(0).funcGroupIdsTable = {FuncGroupIdResult({10}), FuncGroupIdResult({10}),
                                                  FuncGroupIdResult({10})};
    processTestCluster.at(0).processExecutionErrors = {PHMFlatBuffer::s_mockPhmProcessExecutionError_p};
    processTestCluster.at(0).processExecutionErrorValues = {0, 0, 0};
    processTestCluster.at(0).numExmProcsSuccessful = 1;
    processTestCluster.at(0).processNamesStep2 = {"RegularProcess1", "EXMProcess", "STMProcess"};
    // Outputs
    processTestCluster.at(0).isSuccess = true;
    processTestCluster.at(0).expectedLogs = {{"DEBUG", "Successfully created Process States"}};
    processTestCluster.at(0).numProcess = 3;

    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify creation of Process States without exm process**
    ///
    /// _`VerifyCreateProcessStatesTestSet1`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object
    ///           | Simulate config for supervised Processes                      | success: 3 ProcessSates
    ///           | Process 1 : "RegularProcess1"                                 | All processes are registered.
    ///           | Process 2 : "STMProcess"
    ///           | Process 3 : "RegularProcess2"
    ///           | Trigger successful registration for all 3 processes.
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(1).testCaseName = "SuccessfulConstructionWithoutExmProcess";
    // Inputs
    processTestCluster.at(1).configuredProcesses = {PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p,
                                                    PHMFlatBuffer::s_mockProcess_p};
    processTestCluster.at(1).processNamesStep1 = {"RegularProcess1", "STMProcess", "RegularProcess2"};
    processTestCluster.at(1).processTypes = {PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS,
                                             PHMFlatBuffer::ProcessType::ProcessType_STM_PROCESS,
                                             PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS};
    processTestCluster.at(1).processPaths = {"Package/SubPackage/RegularProcess1", "Package/SubPackage/STMProcess",
                                             "Package/SubPackage/RegularProcess2"};
    processTestCluster.at(1).processIds = {INT16_MIN, 100, INT16_MAX};
    processTestCluster.at(1).processRegisterStatus = {true, true, true};
    processTestCluster.at(1).funcGroupStates = {PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    processTestCluster.at(1).funcGroupPaths = {"Package/Package/MachineFG/Startup", "Package/Package/MachineFG/Startup",
                                               "Package/Package/MachineFG/Startup"};
    processTestCluster.at(1).funcGroupIdsTable = {FuncGroupIdResult({10}), FuncGroupIdResult({10}),
                                                  FuncGroupIdResult({10})};
    processTestCluster.at(1).processExecutionErrors = {PHMFlatBuffer::s_mockPhmProcessExecutionError_p};
    processTestCluster.at(1).processExecutionErrorValues = {0, 0, 0};
    processTestCluster.at(1).processNamesStep2 = {"RegularProcess1", "STMProcess", "RegularProcess2"};
    // Outputs
    processTestCluster.at(1).isSuccess = true;
    processTestCluster.at(1).expectedLogs = {{"DEBUG", "Successfully created Process States"}};
    processTestCluster.at(1).numProcess = 3;

    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify failure in creation of Process States due to failed registration**
    ///
    /// _`VerifyCreateProcessStatesTestSet2`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object
    ///           | Simulate failure of process state registration                | failed: 0 ProcessSates
    ///           | Process 1 : "RegularProcess1"                                 | All processes are deregistered.
    ///           | Process 2 : "RegularProcess2"
    ///           | Process 3 : "STMProcess"
    ///           | Trigger successful registration for RegularProcess1 and
    ///           | RegularProcess2.
    ///           | Trigger failed registration for STMProcess.
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(2).testCaseName = "FailedConstructionFailedProcessRegistration";
    // Inputs
    processTestCluster.at(2).configuredProcesses = {PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p,
                                                    PHMFlatBuffer::s_mockProcess_p};
    processTestCluster.at(2).processNamesStep1 = {"RegularProcess1", "RegularProcess2", "STMProcess"};
    processTestCluster.at(2).processTypes = {PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS,
                                             PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS,
                                             PHMFlatBuffer::ProcessType::ProcessType_STM_PROCESS};
    processTestCluster.at(2).processPaths = {"Package/SubPackage/RegularProcess1", "Package/SubPackage/RegularProcess2",
                                             "Package/SubPackage/STMProcess"};
    processTestCluster.at(2).processIds = {10, 20, 30};
    processTestCluster.at(2).funcGroupStates = {PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    processTestCluster.at(2).funcGroupPaths = {"Package/Package/MachineFG/Startup", "Package/Package/MachineFG/Startup",
                                               "Package/Package/MachineFG/Startup"};
    processTestCluster.at(2).funcGroupIdsTable = {FuncGroupIdResult({10}), FuncGroupIdResult({10}),
                                                  FuncGroupIdResult({10})};
    processTestCluster.at(2).processExecutionErrors = {PHMFlatBuffer::s_mockPhmProcessExecutionError_p};
    processTestCluster.at(2).processExecutionErrorValues = {0, 0, 0};
    processTestCluster.at(2).processRegisterStatus = {true, true, false};
    processTestCluster.at(2).processNamesStep2 = {"RegularProcess1", "RegularProcess2"};
    processTestCluster.at(2).processIdsDeregister = {10, 20, 30};
    // Outputs
    processTestCluster.at(2).isSuccess = false;
    processTestCluster.at(2).expectedLogs = {{"ERROR", "Could not create all necessary Process States"}};
    processTestCluster.at(2).numProcess = 0;

    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify failure in creation of Process States for missing supervised process**
    ///
    /// _`VerifyCreateProcessStatesTestSet3`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object.
    ///           | Config does not contain supervised Processes.                 failed: 0 ProcessSates
    ///           | Process() returns nullptr.
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(3).testCaseName = "FailedConstructionMissingSupervisedProcess";
    // Inputs
    processTestCluster.at(3).configuredProcesses_p = {nullptr};
    // Outputs
    processTestCluster.at(3).isSuccess = false;
    processTestCluster.at(3).expectedLogs = {{"ERROR", "Could not create all necessary Process States"}};
    processTestCluster.at(3).numProcess = 0;

    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify failure in creation of Process States due to memory exception**
    ///
    /// _`VerifyCreateProcessStatesTestSet4`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object.
    ///           | Not sufficient memory for creating objects.                   failed: 0 ProcessSates
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(4).testCaseName = "FailedConstructionMemoryException";
    // Inputs
    processTestCluster.at(4).configuredProcesses = {PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p,
                                                    PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p,
                                                    PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p};
    processTestCluster.at(4).mockFailNewOper = true;
    processTestCluster.at(4).mockFailAllocSize = sizeof(ifexm::ProcessState) * 6;
    // Outputs
    processTestCluster.at(4).isSuccess = false;
    processTestCluster.at(4).expectedLogs = {{"ERROR", "Could not create Process States", "std::bad_alloc"},
                                             {"ERROR", "Could not create all necessary Process States"}};
    processTestCluster.at(4).numProcess = 0;

    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify failure of Process States construction for invalid process Id**
    ///
    /// _`VerifyCreateProcessStatesTestSet5`
    /// :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object
    ///           | Simulate config for supervised Processes                      | failure
    ///           | Process 1 : "RegularProcess1"                                 | 0 ProcessStates are constructed.
    ///           | Process 2 : "RegularProcess2"
    ///           | Trigger successful registration and valid process Id for
    ///           | RegularProcess1.
    ///           | Trigger invalid process Id for RegularProcess2.
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(5).testCaseName = "FailedConstructionInvalidProcessId";
    // Inputs
    processTestCluster.at(5).configuredProcesses = {PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p,
                                                    PHMFlatBuffer::s_mockProcess_p};
    processTestCluster.at(5).processNamesStep1 = {"RegularProcess1", "RegularProcess2"};
    processTestCluster.at(5).processTypes = {PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS,
                                             PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS};
    processTestCluster.at(5).processPaths = {"Package/SubPackage/RegularProcess1",
                                             "Package/SubPackage/RegularProcess2"};
    processTestCluster.at(5).funcGroupStates = {PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    processTestCluster.at(5).funcGroupPaths = {"Package/Package/MachineFG/Startup",
                                               "Package/Package/MachineFG/Startup"};
    processTestCluster.at(5).funcGroupIdsTable = {FuncGroupIdResult({10}), FuncGroupIdResult({10})};
    processTestCluster.at(5).processExecutionErrors = {PHMFlatBuffer::s_mockPhmProcessExecutionError_p};
    processTestCluster.at(5).processExecutionErrorValues = {0, 0};
    processTestCluster.at(5).processIds = {100, -1};
    processTestCluster.at(5).processRegisterStatus = {true};
    processTestCluster.at(5).processNamesStep2 = {"RegularProcess1"};
    processTestCluster.at(5).processIdsDeregister = {100};
    // Outputs
    processTestCluster.at(5).isSuccess = false;
    processTestCluster.at(5).expectedLogs = {{"ERROR", "Could not create all necessary Process States"}};
    processTestCluster.at(5).numProcess = 0;

    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify failure of Process States construction for erroneous result of process Id**
    ///
    /// _`VerifyCreateProcessStatesTestSet6`
    /// :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object
    ///           | Simulate config for supervised Processes                      | failure
    ///           | Process 1 : "RegularProcess1"                                 | 0 ProcessSates are constructed.
    ///           | Process 2 : "RegularProcess2"
    ///           | Trigger successful registration and valid process Id for
    ///           | RegularProcess1.
    ///           | Trigger erroneous result of process Id for RegularProcess2.
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(6).testCaseName = "FailedConstructionUnrecoverableErrorProcessId";
    // Inputs
    processTestCluster.at(6).configuredProcesses = {PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p,
                                                    PHMFlatBuffer::s_mockProcess_p};
    processTestCluster.at(6).processNamesStep1 = {"RegularProcess1", "RegularProcess2"};
    processTestCluster.at(6).processTypes = {PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS,
                                             PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS};
    processTestCluster.at(6).processPaths = {"Package/SubPackage/RegularProcess1",
                                             "Package/SubPackage/RegularProcess2"};
    processTestCluster.at(6).funcGroupStates = {PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    processTestCluster.at(6).funcGroupPaths = {"Package/Package/MachineFG/Startup",
                                               "Package/Package/MachineFG/Startup"};
    processTestCluster.at(6).funcGroupIdsTable = {FuncGroupIdResult({10}), FuncGroupIdResult({10})};
    processTestCluster.at(6).processExecutionErrors = {PHMFlatBuffer::s_mockPhmProcessExecutionError_p};
    processTestCluster.at(6).processExecutionErrorValues = {0, 0};
    processTestCluster.at(6).processIds = {100, ProcIdResult(exm::psc::ProcessStateClientErrc::kCommunicationError)};
    processTestCluster.at(6).processRegisterStatus = {true};
    processTestCluster.at(6).processNamesStep2 = {"RegularProcess1"};
    processTestCluster.at(6).processIdsDeregister = {100};
    // Outputs
    processTestCluster.at(6).isSuccess = false;
    processTestCluster.at(6).expectedLogs = {{"ERROR", "Retrieving Process Id from EXM failed", "Communication"},
                                             {"ERROR", "Could not create all necessary Process States"}};
    processTestCluster.at(6).numProcess = 0;

    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify failure of Process States construction for invalid function group Id**
    ///
    /// _`VerifyCreateProcessStatesTestSet7`
    /// :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object
    ///           | Simulate config for supervised Processes                      | failure
    ///           | Process 1 : "RegularProcess1"                                 | 0 ProcessSates are constructed.
    ///           | Process 2 : "EXMProcess"
    ///           | Trigger successful registration and valid process Id for
    ///           | RegularProcess1.
    ///           | Trigger invalid function group Id for EXMProcess.
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(7).testCaseName = "FailedConstructionInvalidFuncGroupId";
    // Inputs
    processTestCluster.at(7).configuredProcesses = {PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p,
                                                    PHMFlatBuffer::s_mockProcess_p};
    processTestCluster.at(7).processNamesStep1 = {"RegularProcess1", "EXMProcess"};
    processTestCluster.at(7).processTypes = {PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS};
    processTestCluster.at(7).processPaths = {"Package/SubPackage/RegularProcess1"};
    processTestCluster.at(7).processIds = {10};
    processTestCluster.at(7).processRegisterStatus = {true};
    processTestCluster.at(7).funcGroupStates = {PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    processTestCluster.at(7).funcGroupPaths = {"Package/Package/MachineFG/Startup",
                                               "Package/Package/MachineFG/Startup"};
    processTestCluster.at(7).funcGroupIdsTable = {FuncGroupIdResult({0}), FuncGroupIdResult({-1})};
    processTestCluster.at(7).numExmProcsSuccessful = 0;
    processTestCluster.at(7).processNamesStep2 = {"RegularProcess1"};
    processTestCluster.at(7).processIdsDeregister = {10};
    // Outputs
    processTestCluster.at(7).isSuccess = false;
    processTestCluster.at(7).expectedLogs = {{"ERROR", "Could not create all necessary Process States"}};
    processTestCluster.at(7).numProcess = 0;

    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify failure of Process States construction for erroneous result of function group Id**
    ///
    /// _`VerifyCreateProcessStatesTestSet8`
    /// :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object
    ///           | Simulate config for supervised Processes                      | failure
    ///           | Process 1 : "RegularProcess1"                                 | 0 ProcessSates are constructed.
    ///           | Process 2 : "EXMProcess"
    ///           | Trigger successful registration and valid process Id for
    ///           | RegularProcess1.
    ///           | Trigger erroneous result of function group Id for EXMProcess.
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(8).testCaseName = "FailedConstructionUnrecoverableErrorFuncGroupId";
    // Inputs
    processTestCluster.at(8).configuredProcesses = {PHMFlatBuffer::s_mockProcess_p, PHMFlatBuffer::s_mockProcess_p,
                                                    PHMFlatBuffer::s_mockProcess_p};
    processTestCluster.at(8).processNamesStep1 = {"RegularProcess1", "EXMProcess"};
    processTestCluster.at(8).processTypes = {PHMFlatBuffer::ProcessType::ProcessType_REGULAR_PROCESS};
    processTestCluster.at(8).processPaths = {"Package/SubPackage/RegularProcess1"};
    processTestCluster.at(8).processIds = {10};
    processTestCluster.at(8).processRegisterStatus = {true};
    processTestCluster.at(8).funcGroupStates = {PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    processTestCluster.at(8).funcGroupPaths = {"Package/Package/MachineFG/Startup",
                                               "Package/Package/MachineFG/Startup"};
    processTestCluster.at(8).funcGroupIdsTable = {
        FuncGroupIdResult({10}), FuncGroupIdResult(exm::psc::ProcessStateClientErrc::kCommunicationError)};
    processTestCluster.at(8).numExmProcsSuccessful = 0;
    processTestCluster.at(8).processNamesStep2 = {"RegularProcess1"};
    processTestCluster.at(8).processIdsDeregister = {10};
    // Outputs
    processTestCluster.at(8).isSuccess = false;
    processTestCluster.at(8).expectedLogs = {
        {"ERROR", "Retrieving Function Group State Ids from EXM failed", "Communication"},
        {"ERROR", "Could not create all necessary Process States"}};
    processTestCluster.at(8).numProcess = 0;

    // clang-format off
    /// @page FlatCfgFactoryUnitTestCases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: Verify no creation of Process States if Process() returns an empty list**
    ///
    /// _`VerifyCreateProcessStatesTestSet9`
    ///
    /// ========= =============================================================== ==================================
    /// Test Step Description                                                     createProcessStates()
    /// ========= =============================================================== ==================================
    ///     1     | Prepare FlatCfgFactory object.
    ///           | Config does not contain supervised Processes.                 failed: 0 ProcessSates
    ///           | Process() returns an empty list.
    /// ========= =============================================================== ==================================
    ///
    /// @endverbatim
    /// @}
    // clang-format on
    processTestCluster.at(9).testCaseName = "SucceedConstructionNoSupervisedProcess";
    // Inputs
    processTestCluster.at(9).configuredProcesses = {};
    // Outputs
    processTestCluster.at(9).isSuccess = true;
    processTestCluster.at(9).expectedLogs = {};
    processTestCluster.at(9).numProcess = 0;

    return ::testing::ValuesIn(processTestCluster);
}

TEST_P(ProcessCreation_Parameterized, VerifyCreateProcessStates)
{
    const auto param = GetParam();
    ara::core::Vector<ifexm::ProcessState> processStates;
    PHMFlatBuffer::MockPhmRefFunctionGroupStates mockPhmRefFunctionGroupStates;
    PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p = &mockPhmRefFunctionGroupStates;
    PHMFlatBuffer::MockPhmProcessExecutionError mockPhmProcessExecutionError;
    PHMFlatBuffer::s_mockPhmProcessExecutionError_p = &mockPhmProcessExecutionError;

    auto phmFlatCfgFactory = createInitializedFactory();
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, Process()).WillRepeatedly(Return(param.configuredProcesses_p));

    Sequence seqProcessNameStep1;
    for (const auto& processNameStep1 : param.processNamesStep1)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_mockProcess_p, shortName())
            .InSequence(seqProcessNameStep1)
            .WillOnce(Return(&processNameStep1));
    }

    EXPECT_CALL(*PHMFlatBuffer::s_mockProcess_p, refFunctionGroupStates())
        .WillRepeatedly(Return(&param.funcGroupStates));

    Sequence seqFuncGroupPath;
    for (const auto& funcGroupPath : param.funcGroupPaths)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, autosarPath())
            .InSequence(seqFuncGroupPath)
            .WillOnce(Return(&funcGroupPath));
    }

    Sequence seqFuncGroupIds;
    for (auto funcGroupIds : param.funcGroupIdsTable)
    {
        EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetFunctionGroupStateIdsByNames(_))
            .InSequence(seqFuncGroupIds)
            .WillOnce(Return(funcGroupIds));
    }

    Sequence seqProcessId;
    for (auto processId : param.processIds)
    {
        EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetIdByProcess(_))
            .InSequence(seqProcessId)
            .WillOnce(Return(processId));
    }

    EXPECT_CALL(*PHMFlatBuffer::s_mockProcess_p, processExecutionErrors())
        .WillRepeatedly(Return(&param.processExecutionErrors));

    Sequence seqProcessExecutionError;
    for (const auto& processExecutionError : param.processExecutionErrorValues)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_mockPhmProcessExecutionError_p, processExecutionError())
            .InSequence(seqProcessExecutionError)
            .WillOnce(Return(processExecutionError));
    }

    Sequence seqProcessType;
    for (const auto& processType : param.processTypes)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_mockProcess_p, processType())
            .InSequence(seqProcessType)
            .WillOnce(Return(processType));
    }

    Sequence seqProcessPath;
    for (const auto& processPath : param.processPaths)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_mockProcess_p, autosarPath())
            .InSequence(seqProcessPath)
            .WillOnce(Return(&processPath));
    }

    Sequence seqIsProcessRegistered;
    for (const auto isProcessRegistered : param.processRegisterStatus)
    {
        EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, registerProcessState(_, _))
            .InSequence(seqIsProcessRegistered)
            .WillOnce(Return(isProcessRegistered));
    }

    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, registerExmProcessState(_)).Times(param.numExmProcsSuccessful);

    Sequence seqProcessNameStep2;
    for (const auto& processNameStep2 : param.processNamesStep2)
    {
        EXPECT_CALL(*ifexm::s_mockProcessState_p, getConfigName())
            .InSequence(seqProcessNameStep2)
            .WillOnce(Return(processNameStep2));
    }

    EXPECT_CALL(*ifexm::s_mockProcessState_p, setFunctionGroupState(_)).Times(param.numExmProcsSuccessful);

    Sequence seqProcessIdDeregister;
    for (const auto processIdDeregister : param.processIdsDeregister)
    {
        EXPECT_CALL(*ifexm::s_mockProcessState_p, getProcessId())
            .InSequence(seqProcessIdDeregister)
            .WillOnce(Return(processIdDeregister));
    }
    EXPECT_CALL(*ifexm::s_mockProcessStateReader_p, deregisterProcessState(_))
        .Times(static_cast<uint16_t>(param.processIdsDeregister.size()));

    s_mockNewSizeOfElementInWhichAllocationToFail = param.mockFailAllocSize;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0;
    s_mockNewfailNewOperation = param.mockFailNewOper;

    processStates.clear();
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createProcessStates(processStates, processStateReader), param.isSuccess);
    logCheck.expectLogs(__LINE__, param.expectedLogs, true /*permissive*/);
    EXPECT_EQ(processStates.size(), param.numProcess);
}

INSTANTIATE_TEST_CASE_P(ProcessCreationTests, ProcessCreation_Parameterized,
                        getProcessCreationTestCluster(), /* get testcase name */
                        [](const ::testing::TestParamInfo<ProcessCreation_Parameterized::ParamType>& paramInfo)
                        { return paramInfo.param.testCaseName.c_str(); });

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of Supervised Entity Interface IPCs**
///
/// _`ValidateCreateSupervisedEntityIfIpcs`
///
/// ========= ========================================================== =========================================
/// Test Step Description                                                createSupervisedEntityIfIpcs()
/// ========= ========================================================== =========================================
///     1     | Prepare FlatCfgFactory object
///     2     | Simulate config for IPC paths, prepare IPC channels
///     3     | PhmSupervisedEntityInterface() returns empty list        success : 0 IPC channels are created
///           | (No SupervisedEntityInterface configured)
///     4     | Validate for 3 Supervised Entities                       success : 3 IPC channels are created
///           | SE 1 : phm_Process1_1_Prototype1                         3 Interface paths are set
///           | SE 2 : phm_Process2_2_Prototype2
///           | SE 3 : phm_Process3_3_Prototype3
///     5     | One SupervisedEntity Interface IPC cannot be created     failed: 0 IPC connections
///     6     | PhmSupervisedEntityInterface() returns a nullptr         failed: 0 IPC connections
///     7     | Not sufficient memory for creating objects               failed: 0 IPC connections
/// ========= ========================================================== =========================================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, ValidateCreateSupervisedEntityIfIpcs)
{
    PHMFlatBuffer::MockPhmSupervisedEntityInterface phmSupervisedEntityInterface;
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = &phmSupervisedEntityInterface;

    ara::core::Vector<ifappl::CheckpointIpcServer> interfaceIpcs;

    // 1. prepare FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    // 2. Simulate config for IPC paths, prepare shared memory
    const char* paths[] = {"/phm_Process1_1_Prototype1", "/phm_Process2_2_Prototype2", "/phm_Process3_3_Prototype3"};
    ara::core::String interfacePath1(paths[0]);
    ara::core::String interfacePath2(paths[1]);
    ara::core::String interfacePath3(paths[2]);

    // 3. Create 0 SupervisedEntities if none are configured
    const PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*> emptyInterfaces;
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
        .WillRepeatedly(Return(&emptyInterfaces));
    EXPECT_EQ(phmFlatCfgFactory->createSupervisedEntityIfIpcs(interfaceIpcs), true);
    EXPECT_EQ(interfaceIpcs.size(), 0);
    interfaceIpcs.clear();

    // 4. Validate for 3 Supervised Entities with 2 Interface Paths
    PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*> interfaces;
    interfaces.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    interfaces.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    interfaces.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
        .WillRepeatedly(
            Return(const_cast<const PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*>*>(
                &interfaces)));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p, interfacePath())
        .Times(3)
        .WillOnce(Return(&interfacePath1))
        .WillOnce(Return(&interfacePath2))
        .WillOnce(Return(&interfacePath3));

    EXPECT_CALL(*ifappl::CheckpointIpcServer::mock, init(_, targetPermission)).Times(3).WillRepeatedly(Return(true));

    EXPECT_EQ(phmFlatCfgFactory->createSupervisedEntityIfIpcs(interfaceIpcs), true);
    EXPECT_EQ(interfaceIpcs.size(), 3);

    interfaceIpcs.clear();

    // 5. One of the SupervisedEntity Interface IPC cannot be created
    interfaces.clear();
    interfaces.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    interfaces.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    interfaces.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
        .WillRepeatedly(
            Return(const_cast<const PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*>*>(
                &interfaces)));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p, interfacePath())
        .Times(3)
        .WillOnce(Return(&interfacePath1))
        .WillOnce(Return(&interfacePath2))
        .WillOnce(Return(&interfacePath3));
    EXPECT_CALL(*ifappl::CheckpointIpcServer::mock, init(_, targetPermission))
        .Times(3)
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createSupervisedEntityIfIpcs(interfaceIpcs), false);
    logCheck.expectLog(
        __LINE__, {"ERROR", "Could not create supervised entity interface IPC with path: /phm_Process3_3_Prototype3"},
        true /*permissive*/);
    EXPECT_EQ(interfaceIpcs.size(), 0);
    interfaceIpcs.clear();

    // 6. PhmSupervisedEntityInterface() returns a nullptr
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface()).WillRepeatedly(Return(nullptr));

    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createSupervisedEntityIfIpcs(interfaceIpcs), false);
    logCheck.expectLog(__LINE__,
                       {"ERROR", "Could not create supervised entity interface IPC", "due to missing configuration"},
                       true /*permissive*/);

    EXPECT_EQ(interfaceIpcs.size(), 0);
    interfaceIpcs.clear();

    // 6. Exception Scenario  : Not sufficient memory for creating objects
    interfaces.clear();
    for (int i = 0; i < 10; i++)
    {
        interfaces.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    }

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
        .WillRepeatedly(
            Return(const_cast<const PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*>*>(
                &interfaces)));

    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifappl::CheckpointIpcServer) * 10;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0;
    s_mockNewfailNewOperation = true;
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createSupervisedEntityIfIpcs(interfaceIpcs), false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create supervised entity interface IPC", "std::bad_alloc"},
                       true /*permissive*/);
    s_mockNewfailNewOperation = false;
    interfaceIpcs.clear();
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of Supervised Entity Interfaces**
///
/// _`ValidateCreateSupervisedEntityIf`
///
/// ========= ========================================================== =========================================
/// Test Step Description                                                createSupervisedEntityIf()
/// ========= ========================================================== =========================================
///     1     | Prepare FlatCfgFactory object
///     2     | Simulate config for 0 SupervisedEntity Interface         success: 0 Interface objects
///     3     | Create 3 SharedMemories
///     4     | Create 3 Processes
///     5     | Simulate config for 3 SupervisedEntity Interface         success: 3 Interface objects
///           | Interface 1 : "SomePath1"
///           | Interface 2 : "SomePath2"
///           | Interface 3 : "SomePath3"
///     6     | Not sufficient memory for creating SupervisedEntity      failed: 0 Interface objects
///           | Interface
/// ========= ========================================================== =========================================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, ValidateCreateSupervisedEntityIf)
{
    PHMFlatBuffer::MockPhmSupervisedEntityInterface phmSupervisedEntityInterface;
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = &phmSupervisedEntityInterface;

    ara::core::Vector<ifappl::SupervisedEntityIfDaemon> interfaces;

    // 1. prepare FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    // 2. Simulate config for 0 supervised entity interfaces
    ara::core::Vector<ifexm::ProcessState> emptyProcessStates{};
    ara::core::Vector<ifappl::CheckpointIpcServer> emptyIpcServers{};
    const PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*> emptyInterfaceCfgs{};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
        .WillRepeatedly(Return(&emptyInterfaceCfgs));
    EXPECT_EQ(phmFlatCfgFactory->createSupervisedEntityIf(interfaces, emptyIpcServers, emptyProcessStates), true);
    EXPECT_EQ(interfaces.size(), 0);
    interfaces.clear();

    // 3. create 3 IPCs
    ara::core::Vector<ifappl::CheckpointIpcServer> ipcServers;
    ipcServers.reserve(3);
    ipcServers.emplace_back();
    ipcServers.emplace_back();
    ipcServers.emplace_back();
    int exptTimes{static_cast<int>(ipcServers.size())};

    // 4. Create 3 Processes
    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2, processCfg3;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processCfg3.processShortName = "Process3";
    processCfg3.processId = 3;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);
    processStates.emplace_back(processCfg3);

    // 5. Simulate config for 3 supervised entity interfaces
    PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*> interfaceCfgs;
    interfaceCfgs.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    interfaceCfgs.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    interfaceCfgs.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);

    const ara::core::String someInterfaceName{"SomeInterfaceName"};
    EXPECT_CALL(*ifappl::CheckpointIpcServer::mock, getPath())
        .Times(exptTimes)
        .WillRepeatedly(Return(someInterfaceName));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
        .WillRepeatedly(
            Return(const_cast<const PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*>*>(
                &interfaceCfgs)));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p, refProcessIndex())
        .Times(exptTimes)
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(2));
    EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfDaemon_p, getInterfaceName())
        .Times(exptTimes)
        .WillRepeatedly(ReturnRef(someInterfaceName));

    EXPECT_EQ(phmFlatCfgFactory->createSupervisedEntityIf(interfaces, ipcServers, processStates), true);
    EXPECT_EQ(interfaces.size(), 3);
    interfaces.clear();

    // 6. Not sufficient memory for creating SupervisedEntity Interface
    for (uint16_t index{0U}; index < 20; index++)
    {
        ipcServers.emplace_back();
    }
    EXPECT_EQ(ipcServers.size(), 23);
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifappl::SupervisedEntityIfDaemon) * 23;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0;

    s_mockNewfailNewOperation = true;
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createSupervisedEntityIf(interfaces, ipcServers, processStates), false);
    logCheck.expectLog(__LINE__,
                       {"ERROR", "Could not create all necessary supervised entity interfaces", "std::bad_alloc"},
                       true /*permissive*/);
    EXPECT_EQ(interfaces.size(), 0);
    s_mockNewfailNewOperation = false;
    interfaces.clear();
    ipcServers.clear();
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of CheckpointObserver objects**
///
/// _`VerifyCreateSupervisionCheckpoints`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    createSupervisionCheckpoints()
/// ========= ============================================================== ==============================
///     1     | Prepare FlatCfgFactory object
///     2     | Prepare 4 Supervision Checkpoints
///     3     | Successful creation of 4 configured checkpoints              success: 4 checkpoint objects
///           | 1: ID 21, Name "Checkpoint1", Process "Process1"
///           |    instanceSpecifier "exe/root/composition/Prototype1"
///           | 2: ID 22, Name "Checkpoint3", Process "Process1"
///           |    instanceSpecifier "exe/root/composition/Prototype1"
///           | 3: ID 23, Name "Checkpoint3", Process "Process2"
///           |    instanceSpecifier "exe/root/composition/Prototype1"
///           | 4: ID 24, Name "Checkpoint4", Process "Process2"
///           |    instanceSpecifier "exe/root/composition/Prototype1"
///     4     | PhmSupervisionCheckpoint() returns a nullptr                 failure: 0 checkpoint objects
///     5     | Not sufficient memory for creating checkpoints               failure: 0 checkpoint objects
///     6     | PhmSupervisionCheckpoint() returns empty list                success: 0 checkpoint objects
///           | (No checkpoint configured)
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, VerifyCreateSupervisionCheckpoints)
{

    PHMFlatBuffer::MockPhmSupervisionCheckpoint mockPhmSupervisionCheckpoint;
    PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p = &mockPhmSupervisionCheckpoint;
    PHMFlatBuffer::MockPhmSupervisedEntityInterface phmSupervisedEntityInterface;
    PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p = &phmSupervisedEntityInterface;

    // 1. prepare FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    // 2. Prepare 4 Supervision Checkpoints
    const ara::core::String checkpointName1("Checkpoint1");
    const ara::core::String checkpointName2("Checkpoint2");
    const ara::core::String checkpointName3("Checkpoint3");
    const ara::core::String checkpointName4("Checkpoint4");
    const ara::core::Vector<PHMFlatBuffer::PhmSupervisionCheckpoint*> phmSCheckpoints{
        PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p,
        PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p};
    int exptTimes{static_cast<int>(phmSCheckpoints.size())};

    PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*> interfaceCfgs;
    interfaceCfgs.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    interfaceCfgs.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    interfaceCfgs.push_back(PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p);
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisedEntityInterface())
        .WillRepeatedly(
            Return(const_cast<const PHMFlatBuffer::FlatBufferVector<PHMFlatBuffer::PhmSupervisedEntityInterface*>*>(
                &interfaceCfgs)));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisedEntityInterface_p, refProcessIndex())
        .Times(exptTimes)
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(1));

    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2, processCfg3;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisionCheckpoint()).WillRepeatedly(Return(&phmSCheckpoints));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, shortName())
        .Times(exptTimes)
        .WillOnce(Return(&checkpointName1))
        .WillOnce(Return(&checkpointName2))
        .WillOnce(Return(&checkpointName3))
        .WillOnce(Return(&checkpointName4));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, checkpointId())
        .Times(exptTimes)
        .WillOnce(Return(21))
        .WillOnce(Return(22))
        .WillOnce(Return(23))
        .WillOnce(Return(24));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, refInterfaceIndex())
        .Times(exptTimes)
        .WillOnce(Return(0))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(1));

    // 3. Successful creation of 4 configured checkpoints
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;
    ara::core::Vector<ifappl::SupervisedEntityIfDaemon> interfaces;
    ifappl::CheckpointIpcServer ipcServer;
    interfaces.emplace_back(ipcServer, "/phm_processName_InstanceSpecifierHash");
    interfaces.emplace_back(ipcServer, "/phm_processName_InstanceSpecifierHash");

    int16_t numberOfCheckpointsConfigured = 4;
    EXPECT_CALL(*ifappl::s_mockSupervisedEntityIfDaemon_p, attachCheckpoint(_))
        .Times(static_cast<uint16_t>(numberOfCheckpointsConfigured));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getConfigName())
        .Times(static_cast<uint16_t>(numberOfCheckpointsConfigured))
        .WillOnce(Return("Checkpoint1"))
        .WillOnce(Return("Checkpoint2"))
        .WillOnce(Return("Checkpoint3"))
        .WillOnce(Return("Checkpoint4"));

    EXPECT_EQ(phmFlatCfgFactory->createSupervisionCheckpoints(checkpoints, interfaces, processStates), true);
    EXPECT_EQ(checkpoints.size(), 4);
    checkpoints.clear();

    // 4. PhmSupervisionCheckpoint() returns a nullptr
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisionCheckpoint()).WillRepeatedly(Return(nullptr));
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createSupervisionCheckpoints(checkpoints, interfaces, processStates), false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create all necessary supervision checkpoints"},
                       true /*permissive*/);
    EXPECT_EQ(checkpoints.size(), 0);
    checkpoints.clear();

    // 5. Not sufficient memory for creating checkpoints
    const ara::core::Vector<PHMFlatBuffer::PhmSupervisionCheckpoint*> phmSCheckpointsMultiple{
        PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p,
        PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p,
        PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p,
        PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p,
        PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p,
        PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p,
        PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p, PHMFlatBuffer::s_mockPhmSupervisionCheckpoint_p};
    exptTimes = static_cast<int>(phmSCheckpointsMultiple.size());

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisionCheckpoint())
        .WillRepeatedly(Return(&phmSCheckpointsMultiple));

    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifappl::CheckpointObserver) * exptTimes;
    s_mockNewfailNewOperation = true;
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createSupervisionCheckpoints(checkpoints, interfaces, processStates), false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create supervision worker objects", "std::bad_alloc"},
                       true /*permissive*/);
    s_mockNewfailNewOperation = false;

    // 6. PhmSupervisionCheckpoint() returns empty list (no checkpoints configured)
    const ara::core::Vector<PHMFlatBuffer::PhmSupervisionCheckpoint*> phmSCheckpointsEmpty{};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmSupervisionCheckpoint())
        .WillRepeatedly(Return(&phmSCheckpointsEmpty));
    EXPECT_EQ(phmFlatCfgFactory->createSupervisionCheckpoints(checkpoints, interfaces, processStates), true);
    EXPECT_EQ(checkpoints.size(), 0);
    checkpoints.clear();
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of AliveSupervision objects**
///
/// _`VerifyCreateAliveSupervisions`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    createAliveSupervisions()
/// ========= ============================================================== ==============================
///    1      | Prepare a vector of test cluster data:
///    1.1    | _`VerifySuccessfulCreationOfAliveSupervisions`
///           | Valid configuration for alive supervision                     | true
///           | Alive sup. 1:                                                 | aliveSupervisions : 3
///           |   Name: "AliveSupervision_se0_1"
///           |   refCheckPointIndex: 0
///           |   aliveReferenceCycle: 10
///           |   minAliveIndications: 4, maxAliveIndications: 9
///           |   isMinCheckDisabled: false, isMaxCheckDisabled: false
///           |   failedSupervisionCyclesTolerance: 2
///           |   refProcessIndex: 0
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: 20
///           | Alive sup. 2:
///           |   Name: "AliveSupervision_se0_2"
///           |   refCheckPointIndex: 1
///           |   aliveReferenceCycle: 20
///           |   minAliveIndications: 0, maxAliveIndications: 12
///           |   isMinCheckDisabled: true, isMaxCheckDisabled: false
///           |   failedSupervisionCyclesTolerance: 3
///           |   refProcessIndex: 1
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: 20
///           | Alive sup. 3:
///           |   Name: "AliveSupervision_se0_3"
///           |   refCheckPointIndex: 2
///           |   aliveReferenceCycle: 30
///           |   minAliveIndications: 6, maxAliveIndications: 4294967295U
///           |   isMinCheckDisabled: false, isMaxCheckDisabled: true
///           |   failedSupervisionCyclesTolerance: 4
///           |   refProcessIndex: 2
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: 20
///    1.2    | _`VerifyCreateAliveSupervisionsFGError`
///           | :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`
///           | Simulate valid function group state Id for following          | false
///           | configuration                                                 | aliveSupervisions : 0
///           |   Name: "AliveSupervision_se0_1"
///           |   refCheckPointIndex: 0
///           |   aliveReferenceCycle: 10
///           |   minAliveIndications: 4, maxAliveIndications: 9
///           |   isMinCheckDisabled: false, isMaxCheckDisabled: false
///           |   failedSupervisionCyclesTolerance: 2
///           |   refProcessIndex: 0
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: 20
///           | Simulate invalid function group state Id for following
///           | configuration
///           |   Name: "AliveSupervision_se0_2"
///           |   refCheckPointIndex: 1
///           |   aliveReferenceCycle: 20
///           |   minAliveIndications: 1, maxAliveIndications: 12
///           |   isMinCheckDisabled: false, isMaxCheckDisabled: false
///           |   failedSupervisionCyclesTolerance: 3
///           |   refProcessIndex: 1
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: -1
///    1.3    | _`VerifyCreateAliveSupervisionOutOfMemory`
///           | Exception scenario : memory not available for creating        | false
///           | alive supervision                                             | aliveSupervisions : 0
///    1.4    | _`VerifyCreateNoAliveSupervision`
///           | Alive supervision vector returns a nullptr.                   | true
///           | Simulated interface-only configuration (no supervisions       | aliveSupervisions : 0
///           | configured)
///    1.5    | Alive supervision vector returns an empty vector.             | true
///           | Simulated interface-only configuration (no supervisions       | aliveSupervisions : 0
///           | configured)
///    2      | Prepare FlatCfgFactory object, vector of process states,
///           | vector of checkpoints observers
///    3      | Test alive construction for each scenario from test cluster
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}

// Test cluster structure
struct AliveCreation
{
    ara::core::String testCaseName{"Default"};
    // Inputs
    ara::core::Vector<PHMFlatBuffer::PhmAliveSupervision*> aliveSupervisions{};
    ara::core::Vector<PHMFlatBuffer::PhmAliveSupervision*>* aliveSupervisions_p{&aliveSupervisions};
    ara::core::Vector<ara::core::String> aliveCfgNamesStep1{};
    ara::core::Vector<double> aliveRefCycMs{};
    ara::core::Vector<timers::NanoSecondType> aliveRefCycNs{};
    ara::core::Vector<uint32_t> minAliveInd{};
    ara::core::Vector<uint32_t> maxAliveInd{};
    ara::core::Vector<bool> isMinCheckDis{};
    ara::core::Vector<bool> isMaxCheckDis{};
    ara::core::Vector<uint32_t> failedSupCycTol{};
    ara::core::Vector<uint32_t> refCheckPointIdx{};
    ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*> refStates{};
    ara::core::Vector<ara::core::String> autosarPaths{};
    ara::core::Vector<ara::core::Vector<int16_t>> funGrpIdsTable{};
    ara::core::Vector<size_t> refProcIdx{};
    ara::core::Vector<ara::core::String> aliveCfgNamesStep2{};
    bool mockFailNewOper{false};
    size_t mockFailAllocSize{0U};

    // Outputs
    uint32_t debugLogTimes{0U};
    uint32_t informLogTimes{0U};
    bool isAliveCreationSuccess{false};
    size_t numAliveSize{0U};
};

class AliveCreation_Parameterized : public FlatCfgFactory_UT, public ::testing::WithParamInterface<AliveCreation>
{
};

ara::core::Vector<AliveCreation> aliveTestCluster(5);

auto getAliveCreationTestCluster()
{
    // 1
    // Test data 1.1
    aliveTestCluster.at(0).testCaseName = "SuccessfulConstruction";
    // Inputs
    aliveTestCluster.at(0).aliveSupervisions = {PHMFlatBuffer::s_MockPhmAliveSupervision_p,
                                                PHMFlatBuffer::s_MockPhmAliveSupervision_p,
                                                PHMFlatBuffer::s_MockPhmAliveSupervision_p};
    aliveTestCluster.at(0).aliveCfgNamesStep1 = {"AliveSupervision_se0_1", "AliveSupervision_se0_2",
                                                 "AliveSupervision_se0_3"};
    aliveTestCluster.at(0).aliveRefCycMs = {10.0, 20.0, 30.0};
    for (auto refCycMs : aliveTestCluster.at(0).aliveRefCycMs)
    {
        aliveTestCluster.at(0).aliveRefCycNs.push_back(static_cast<timers::NanoSecondType>(refCycMs * 1000000));
    }
    aliveTestCluster.at(0).minAliveInd = {4, 0, 6};
    aliveTestCluster.at(0).maxAliveInd = {9, 12, 4294967295U};
    aliveTestCluster.at(0).isMinCheckDis = {false, true, false};
    aliveTestCluster.at(0).isMaxCheckDis = {false, false, true};
    aliveTestCluster.at(0).failedSupCycTol = {2, 3, 4};
    aliveTestCluster.at(0).refCheckPointIdx = {0, 1, 2};
    aliveTestCluster.at(0).refStates = {PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p,
                                        PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    aliveTestCluster.at(0).autosarPaths = {
        "Package/Package/FunctionGroup/State1", "Package/Package/FunctionGroup/State2",
        "Package/Package/FunctionGroup/State1", "Package/Package/FunctionGroup/State2",
        "Package/Package/FunctionGroup/State1", "Package/Package/FunctionGroup/State2"};
    aliveTestCluster.at(0).funGrpIdsTable = {{10, 20}, {10, 20}, {10, 20}};
    aliveTestCluster.at(0).refProcIdx = {0, 1, 2};
    aliveTestCluster.at(0).aliveCfgNamesStep2 = {"AliveSupervision_se0_1", "AliveSupervision_se0_2",
                                                 "AliveSupervision_se0_3"};
    aliveTestCluster.at(0).mockFailNewOper = false;
    aliveTestCluster.at(0).mockFailAllocSize = 0;

    // Outputs
    aliveTestCluster.at(0).debugLogTimes = 3;
    aliveTestCluster.at(0).informLogTimes = 1;
    aliveTestCluster.at(0).isAliveCreationSuccess = true;
    aliveTestCluster.at(0).numAliveSize = 3;

    // Test data 1.2
    aliveTestCluster.at(1).testCaseName = "FailedConstructionInvalidFGState";
    // Inputs
    aliveTestCluster.at(1).aliveSupervisions = {PHMFlatBuffer::s_MockPhmAliveSupervision_p,
                                                PHMFlatBuffer::s_MockPhmAliveSupervision_p,
                                                PHMFlatBuffer::s_MockPhmAliveSupervision_p};
    aliveTestCluster.at(1).aliveCfgNamesStep1 = {"AliveSupervision_se0_1", "AliveSupervision_se0_2"};
    aliveTestCluster.at(1).aliveRefCycMs = {10.0, 20.0};
    for (auto refCycMs : aliveTestCluster.at(1).aliveRefCycMs)
    {
        aliveTestCluster.at(1).aliveRefCycNs.push_back(static_cast<timers::NanoSecondType>(refCycMs * 1000000));
    }
    aliveTestCluster.at(1).minAliveInd = {4, 1};
    aliveTestCluster.at(1).maxAliveInd = {9, 12};
    aliveTestCluster.at(1).isMinCheckDis = {false, false};
    aliveTestCluster.at(1).isMaxCheckDis = {false, false};
    aliveTestCluster.at(1).failedSupCycTol = {2, 3};
    aliveTestCluster.at(1).refCheckPointIdx = {0, 1};
    aliveTestCluster.at(1).refStates = {PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p,
                                        PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    aliveTestCluster.at(1).autosarPaths = {
        "Package/Package/FunctionGroup/State1", "Package/Package/FunctionGroup/State2",
        "Package/Package/FunctionGroup/State1", "Package/Package/FunctionGroup/State2"};
    aliveTestCluster.at(1).funGrpIdsTable = {{10, 20}, {10, -1}};
    aliveTestCluster.at(1).refProcIdx = {0};
    aliveTestCluster.at(1).aliveCfgNamesStep2 = {"AliveSupervision_se0_1"};
    aliveTestCluster.at(1).mockFailNewOper = false;
    aliveTestCluster.at(1).mockFailAllocSize = 0;

    // Outputs
    aliveTestCluster.at(1).debugLogTimes = 1;
    aliveTestCluster.at(1).informLogTimes = 0;
    aliveTestCluster.at(1).isAliveCreationSuccess = false;
    aliveTestCluster.at(1).numAliveSize = 0;

    // Test data 1.3
    aliveTestCluster.at(2).testCaseName = "FailedConstructionMemoryException";
    // Inputs
    aliveTestCluster.at(2).aliveSupervisions = {
        PHMFlatBuffer::s_MockPhmAliveSupervision_p, PHMFlatBuffer::s_MockPhmAliveSupervision_p,
        PHMFlatBuffer::s_MockPhmAliveSupervision_p, PHMFlatBuffer::s_MockPhmAliveSupervision_p,
        PHMFlatBuffer::s_MockPhmAliveSupervision_p, PHMFlatBuffer::s_MockPhmAliveSupervision_p};
    aliveTestCluster.at(2).mockFailNewOper = true;
    aliveTestCluster.at(2).mockFailAllocSize = sizeof(supervision::Alive) * 6;

    // Outputs
    aliveTestCluster.at(2).debugLogTimes = 0;
    aliveTestCluster.at(2).informLogTimes = 0;
    aliveTestCluster.at(2).isAliveCreationSuccess = false;
    aliveTestCluster.at(2).numAliveSize = 0;

    // Test data 1.4
    aliveTestCluster.at(3).testCaseName = "SuccessfulConstructionEmptyAliveSupervision_Nullptr";
    // Inputs
    aliveTestCluster.at(3).aliveSupervisions_p = nullptr;
    aliveTestCluster.at(3).mockFailNewOper = false;
    aliveTestCluster.at(3).mockFailAllocSize = 0;

    // Outputs
    aliveTestCluster.at(3).debugLogTimes = 0;
    aliveTestCluster.at(3).informLogTimes = 1;
    aliveTestCluster.at(3).isAliveCreationSuccess = true;
    aliveTestCluster.at(3).numAliveSize = 0;

    // Test data 1.5
    aliveTestCluster.at(4).testCaseName = "SuccessfulConstructionEmptyAliveSupervision_EmptyList";
    // Inputs
    aliveTestCluster.at(4).aliveSupervisions_p = {};
    aliveTestCluster.at(4).mockFailNewOper = false;
    aliveTestCluster.at(4).mockFailAllocSize = 0;

    // Outputs
    aliveTestCluster.at(4).debugLogTimes = 0;
    aliveTestCluster.at(4).informLogTimes = 1;
    aliveTestCluster.at(4).isAliveCreationSuccess = true;
    aliveTestCluster.at(4).numAliveSize = 0;

    return ::testing::ValuesIn(aliveTestCluster);
}

TEST_P(AliveCreation_Parameterized, VerifyCreateAliveSupervisions)
{
    const auto param = GetParam();

    // 2
    PHMFlatBuffer::MockPhmAliveSupervision mockPhmAliveSupervision;
    PHMFlatBuffer::s_MockPhmAliveSupervision_p = &mockPhmAliveSupervision;
    PHMFlatBuffer::MockPhmRefFunctionGroupStates mockPhmRefFunctionGroupStates;
    PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p = &mockPhmRefFunctionGroupStates;

    auto phmFlatCfgFactory = createInitializedFactory();

    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2, processCfg3;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processCfg3.processShortName = "Process3";
    processCfg3.processId = 3;

    ara::core::Vector<ifappl::CheckpointObserver> checkpointObservers;

    ara::core::Vector<supervision::Alive> aliveSupervisions;

    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);
    processStates.emplace_back(processCfg3);
    checkpointObservers.emplace_back("mockCheckpointObserver0", 0U, nullptr);
    checkpointObservers.emplace_back("mockCheckpointObserver1", 1U, nullptr);
    checkpointObservers.emplace_back("mockCheckpointObserver2", 2U, nullptr);

    // 3
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmAliveSupervision())
        .WillRepeatedly(Return((param.aliveSupervisions_p)));
    Sequence seqAliveCfgNamesStep1;
    for (auto aliveCfgNameStep1Iter : param.aliveCfgNamesStep1)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, ruleContextKey())
            .InSequence(seqAliveCfgNamesStep1)
            .WillOnce(Return(&aliveCfgNameStep1Iter));
    }
    Sequence seqAliveRefCycMs;
    for (auto aliveRefCycMsIter : param.aliveRefCycMs)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, aliveReferenceCycle())
            .InSequence(seqAliveRefCycMs)
            .WillOnce(Return(aliveRefCycMsIter));
    }
    Sequence seqAliveRefCycNs;
    for (auto aliveRefCycNsIter : param.aliveRefCycNs)
    {
        EXPECT_CALL(*timers::s_mockTimeConversion_p, convertMilliSecToNanoSec(_))
            .InSequence(seqAliveRefCycNs)
            .WillOnce(Return(aliveRefCycNsIter));
    }
    Sequence seqMinAliveInd;
    for (auto minAliveIndIter : param.minAliveInd)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, minAliveIndications())
            .InSequence(seqMinAliveInd)
            .WillOnce(Return(minAliveIndIter));
    }
    Sequence seqMaxAliveInd;
    for (auto maxAliveIndIter : param.maxAliveInd)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, maxAliveIndications())
            .InSequence(seqMaxAliveInd)
            .WillOnce(Return(maxAliveIndIter));
    }
    Sequence seqIsMinCheckDis;
    for (auto isMinCheckDisIter : param.isMinCheckDis)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, isMinCheckDisabled())
            .InSequence(seqIsMinCheckDis)
            .WillOnce(Return(isMinCheckDisIter));
    }
    Sequence seqIsMaxCheckDis;
    for (auto isMaxCheckDisIter : param.isMaxCheckDis)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, isMaxCheckDisabled())
            .InSequence(seqIsMaxCheckDis)
            .WillOnce(Return(isMaxCheckDisIter));
    }
    Sequence seqFailedSupCycTol;
    for (auto failedSupCycTolIter : param.failedSupCycTol)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, failedSupervisionCyclesTolerance())
            .InSequence(seqFailedSupCycTol)
            .WillOnce(Return(failedSupCycTolIter));
    }
    Sequence seqRefCheckPointIdx;
    for (auto refCheckPointIdxIter : param.refCheckPointIdx)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, refCheckPointIndex())
            .InSequence(seqRefCheckPointIdx)
            .WillOnce(Return(refCheckPointIdxIter));
    }
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, refFunctionGroupStates())
        .WillRepeatedly(Return(&param.refStates));
    Sequence seqAutosarPath;
    for (auto autosarPathIter : param.autosarPaths)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, autosarPath())
            .InSequence(seqAutosarPath)
            .WillOnce(Return(&autosarPathIter));
    }
    Sequence seqFunGrpIds;
    for (auto funGrpIdsIter : param.funGrpIdsTable)
    {
        EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetFunctionGroupStateIdsByNames(_))
            .InSequence(seqFunGrpIds)
            .WillOnce(Return(funGrpIdsIter));
    }
    Sequence seqRefProcIdx;
    for (auto refProcIdxIter : param.refProcIdx)
    {
        EXPECT_CALL(*PHMFlatBuffer::s_MockPhmAliveSupervision_p, refProcessIndex())
            .InSequence(seqRefProcIdx)
            .WillOnce(Return(refProcIdxIter));
    }
    Sequence seqAliveCfgNamesStep2;
    for (auto aliveCfgNameStep2Iter : param.aliveCfgNamesStep2)
    {
        EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
            .InSequence(seqAliveCfgNamesStep2)
            .WillOnce(Return(aliveCfgNameStep2Iter.c_str()));
    }

    s_mockNewfailNewOperation = param.mockFailNewOper;
    s_mockNewSizeOfElementInWhichAllocationToFail = param.mockFailAllocSize;

    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createAliveSupervisions(aliveSupervisions, checkpointObservers, processStates),
              param.isAliveCreationSuccess);
    if (!param.isAliveCreationSuccess)
    {
        logCheck.expectLog(__LINE__, {"ERROR", "Could not create all necessary alive supervision worker objects"},
                           true /*permissive*/);
    }
    else
    {
        logCheck.expectNoMatch(__LINE__, {"ERROR"});
    }
    EXPECT_EQ(aliveSupervisions.size(), param.numAliveSize);

    aliveSupervisions.clear();
    checkpointObservers.clear();
    processStates.clear();
}

INSTANTIATE_TEST_CASE_P(AliveCreationTests, AliveCreation_Parameterized,
                        getAliveCreationTestCluster(), /* get testcase name */
                        [](const ::testing::TestParamInfo<AliveCreation_Parameterized::ParamType>& paramInfo)
                        { return paramInfo.param.testCaseName.c_str(); });

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if Logical Supervision factory (createLogicalSupervisions) is behaving correct if no
/// LogicalSupervision is configured**
///
/// _`createLogicalSupervisions_NoSupervisionConfigured_Nullptr`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Return value /
///                                                                          created Logical objects
/// ========= ============================================================== ==============================
/// 1         | Prepare
///           | - PhmLogicalSupervision() deliver nullptr
/// 2         | Call createLogicalSupervisions()                             true / 0
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, createLogicalSupervisions_NoSupervisionConfigured_Nullptr)
{
    PHMFlatBuffer::s_MockPhmLogicalSupervision_p = new PHMFlatBuffer::MockPhmLogicalSupervision();

    // 1. Prepare

    // Create FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    // 2. Prepare a vector of 3 process states
    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2, processCfg3;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processCfg3.processShortName = "Process3";
    processCfg3.processId = 3;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);
    processStates.emplace_back(processCfg3);
    ara::core::Vector<supervision::Logical> logicalSupervisions;
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;

    // Prepare configured Logical Supervisions (no supervisions resp. null pointer)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*>* supervisions_p = nullptr;

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLogicalSupervision()).WillRepeatedly(Return(supervisions_p));

    // 2. Call SUT
    EXPECT_EQ(phmFlatCfgFactory->createLogicalSupervisions(logicalSupervisions, checkpoints, processStates), true);

    ASSERT_EQ(logicalSupervisions.size(), 0);

    // Clean up

    delete PHMFlatBuffer::s_MockPhmLogicalSupervision_p;
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if Logical Supervision factory (createLogicalSupervisions) is behaving correct if no 0
/// LogicalSupervision are configured**
///
/// _`createLogicalSupervisions_NoSupervisionConfigured_EmptyList`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Return value /
///                                                                          created Logical objects
/// ========= ============================================================== ==============================
/// 1         | Prepare
///           | - PhmLogicalSupervision() deliver vector with 0 elements
/// 2         | Call createLogicalSupervisions()                             true / 0
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, createLogicalSupervisions_NoSupervisionConfigured_EmptyList)
{
    PHMFlatBuffer::s_MockPhmLogicalSupervision_p = new PHMFlatBuffer::MockPhmLogicalSupervision();

    // 1. Prepare

    // Create FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    ara::core::Vector<ifexm::ProcessState> processStates;
    ara::core::Vector<supervision::Logical> logicalSupervisions;
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;

    // Prepare configured Logical Supervisions (0 supervisions resp. empty vector)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*> supervisions;
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*>* supervisions_p = &supervisions;

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLogicalSupervision()).WillRepeatedly(Return(supervisions_p));

    // 2. Call SUT
    EXPECT_EQ(phmFlatCfgFactory->createLogicalSupervisions(logicalSupervisions, checkpoints, processStates), true);
    ASSERT_EQ(logicalSupervisions.size(), 0);

    // Clean up

    delete PHMFlatBuffer::s_MockPhmLogicalSupervision_p;
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if Logical Supervision factory (createLogicalSupervisions) is correctly catching exceptions
/// (mainly bad alloc)**
///
/// _`createLogicalSupervisions_CatchException`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Return value /
///                                                                          created Logical objects
/// ========= ============================================================== ==============================
/// 1         | Prepare
///           | - PhmLogicalSupervision() deliver vector with 3 elements
///           | - Mock new operator and let is fail (throws std::bad_alloc)
/// 2         | Call createLogicalSupervisions()                             false / 0
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, createLogicalSupervisions_CatchException)
{
    PHMFlatBuffer::s_MockPhmLogicalSupervision_p = new PHMFlatBuffer::MockPhmLogicalSupervision();

    // 1. Prepare

    // Create FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    ara::core::Vector<ifexm::ProcessState> processStates;
    ara::core::Vector<supervision::Logical> logicalSupervisions;
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;

    // Prepare configured Logical Supervisions (3 supervisions)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*> supervisions{
        PHMFlatBuffer::s_MockPhmLogicalSupervision_p, PHMFlatBuffer::s_MockPhmLogicalSupervision_p,
        PHMFlatBuffer::s_MockPhmLogicalSupervision_p};
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*>* supervisions_p = &supervisions;

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLogicalSupervision()).WillRepeatedly(Return(supervisions_p));

    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Logical) * supervisions.size();
    // Activate failing new()-operator
    s_mockNewfailNewOperation = true;

    // 2. Call SUT
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createLogicalSupervisions(logicalSupervisions, checkpoints, processStates), false);
    logCheck.expectLog(__LINE__,
                       {"ERROR", "Could not create all necessary logical supervision worker objects", "std::bad_alloc"},
                       true /*permissive*/);

    // Deactivate failing new()-operator again
    s_mockNewfailNewOperation = false;
    ASSERT_EQ(logicalSupervisions.size(), 0);

    // Clean up

    delete PHMFlatBuffer::s_MockPhmLogicalSupervision_p;
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if Logical Supervision factory (createLogicalSupervisions) is correctly handling a
/// LogicalSupervision configuration without Function Group States, Processes, checkpoints nor transitions**
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Return value /
///                                                                          created Logical objects
/// ========= ============================================================== ==============================
/// 1         | Prepare
///           | - PhmLogicalSupervision() deliver vector with 1 element
///           | - refFunctionGroupStates() deliver 0 elements
///           | - refProcesses() deliver 0 elements
///           | - checkpoints() deliver 0 elements
///           | - transitions() deliver 0 elements
///           | - ruleContextKey() deliver "key"
/// 2         | Call createLogicalSupervisions()                             true / 1
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, createLogicalSupervisions_SingleSupervisionAllContainersWithZeroElements)
{
    PHMFlatBuffer::s_MockPhmLogicalSupervision_p = new PHMFlatBuffer::MockPhmLogicalSupervision();

    // 1. Prepare

    // Create FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    ara::core::Vector<ifexm::ProcessState> processStates;
    ara::core::Vector<supervision::Logical> logicalSupervisions;
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;

    // Prepare configured Logical Supervisions (1 supervision)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*> supervisions{
        PHMFlatBuffer::s_MockPhmLogicalSupervision_p};
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*>* supervisions_p = &supervisions;
    // Prepare configured Function Group States (0 states resp. empty vector)
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*> functionGroupStates;
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>* functionGroupStates_p = &functionGroupStates;
    // Prepare configured Processes (0 processes resp. empty vector)
    const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*> processes;
    const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>* processes_p = &processes;
    // Prepare configured Rule Context Key
    const ara::core::String* ruleContextKey_p = new ara::core::String("key");
    // Prepare configured PhmLogicalCheckpoints (0 PhmLogicalCheckpoints resp. empty vector)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalCheckpoint*> logicalCheckpoints;
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalCheckpoint*>* logicalCheckpoints_p = &logicalCheckpoints;
    // Prepare configured PhmLogicalTransitions (0 PhmLogicalTransitions resp. empty vector)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalTransition*> logicalTransitions;
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalTransition*>* logicalTransitions_p = &logicalTransitions;

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLogicalSupervision()).WillRepeatedly(Return(supervisions_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, refFunctionGroupStates())
        .WillRepeatedly(Return(functionGroupStates_p));
    ara::core::Vector<int16_t> funcGroupId{};
    EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetFunctionGroupStateIdsByNames(_))
        .WillRepeatedly(Return(funcGroupId));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, refProcesses()).WillRepeatedly(Return(processes_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, ruleContextKey())
        .WillRepeatedly(Return(ruleContextKey_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, checkpoints())
        .WillRepeatedly(Return(logicalCheckpoints_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, transitions())
        .WillRepeatedly(Return(logicalTransitions_p));
    EXPECT_CALL(*supervision::s_mockLogical_p, addGraph(IsEmpty(), IsEmpty())).Times(1);
    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(1)
        .WillOnce(Return(ruleContextKey_p->c_str()));

    // 2. Call SUT
    EXPECT_EQ(phmFlatCfgFactory->createLogicalSupervisions(logicalSupervisions, checkpoints, processStates), true);

    ASSERT_EQ(logicalSupervisions.size(), 1);
    EXPECT_EQ(logicalSupervisions[0].processTracker.k_activeFunctionGroupStates.size(), 0);
    EXPECT_EQ(logicalSupervisions[0].processTracker.k_refProcesses.size(), 0);

    // Clean up

    delete ruleContextKey_p;
    delete PHMFlatBuffer::s_MockPhmLogicalSupervision_p;
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if Logical Supervision factory (createLogicalSupervisions) is correctly handling a
/// LogicalSupervision configuration with multiple Function Group States, Processes, checkpoints and transitions**
///
/// _`createLogicalSupervisions_SingleSupervisionAllContainersWithMultipleElements`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Return value /
///                                                                          created Logical objects
/// ========= ============================================================== ==============================
/// 1         | Prepare
///           | - PhmLogicalSupervision() deliver vector with 1 element
///           | - refFunctionGroupStates() deliver 2 elements and
///               Function Group Ids are valid.
///           | - refProcesses() deliver 2 elements
///           | - checkpoints() deliver 3 elements
///           | - transitions() deliver 2 elements
///           | - ruleContextKey() deliver "key"
/// 2         | Call createLogicalSupervisions()                             true / 1
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, createLogicalSupervisions_SingleSupervisionAllContainersWithMultipleElements)
{
    PHMFlatBuffer::s_MockPhmLogicalSupervision_p = new PHMFlatBuffer::MockPhmLogicalSupervision();
    PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p = new PHMFlatBuffer::MockPhmRefFunctionGroupStates();
    PHMFlatBuffer::s_mockPhmRefProcess_p = new PHMFlatBuffer::MockPhmRefProcess();
    PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p = new PHMFlatBuffer::MockPhmLogicalCheckpoint();
    PHMFlatBuffer::s_MockPhmLogicalTransition_p = new PHMFlatBuffer::MockPhmLogicalTransition();

    // 1. Prepare

    // Create FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    ara::core::Vector<supervision::Logical> logicalSupervisions;
    ara::core::Vector<ifappl::CheckpointObserver> checkpointObservers;

    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2, processCfg3, processCfg4;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processCfg3.processShortName = "Process3";
    processCfg3.processId = 3;
    processCfg4.processShortName = "Process4";
    processCfg4.processId = 4;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);
    processStates.emplace_back(processCfg3);
    processStates.emplace_back(processCfg4);
    checkpointObservers.emplace_back("checkpointObserver1", 110U, &processStates[0]);
    checkpointObservers.emplace_back("checkpointObserver2", 120U, &processStates[1]);
    checkpointObservers.emplace_back("checkpointObserver3", 130U, &processStates[2]);
    checkpointObservers.emplace_back("checkpointObserver4", 140U, &processStates[3]);

    // Prepare configured Logical Supervisions (1 supervision)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*> supervisions{
        PHMFlatBuffer::s_MockPhmLogicalSupervision_p};
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*>* supervisions_p = &supervisions;
    // Prepare configured Function Group States (2 states)
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*> functionGroupStates{
        PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>* functionGroupStates_p = &functionGroupStates;
    // Prepare configured Processes (2 processes)
    const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*> processes{PHMFlatBuffer::s_mockPhmRefProcess_p,
                                                                     PHMFlatBuffer::s_mockPhmRefProcess_p};
    const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>* processes_p = &processes;
    // Prepare configured Rule Context Key
    const ara::core::String* ruleContextKey_p = new ara::core::String("key");
    // Prepare configured PhmLogicalCheckpoints (3 PhmLogicalCheckpoints)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalCheckpoint*> logicalCheckpoints{
        PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p, PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p,
        PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p};
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalCheckpoint*>* logicalCheckpoints_p = &logicalCheckpoints;
    // Prepare configured PhmLogicalTransitions (2 PhmLogicalTransitions)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalTransition*> logicalTransitions{
        PHMFlatBuffer::s_MockPhmLogicalTransition_p, PHMFlatBuffer::s_MockPhmLogicalTransition_p};
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalTransition*>* logicalTransitions_p = &logicalTransitions;

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLogicalSupervision()).WillRepeatedly(Return(supervisions_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, refFunctionGroupStates())
        .WillRepeatedly(Return(functionGroupStates_p));
    ara::core::String autosarPath1("Package/Package/FunctionGroup/State1");
    ara::core::String autosarPath2("Package/Package/FunctionGroup/State2");
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, autosarPath())
        .Times(2)
        .WillOnce(Return(&autosarPath1))
        .WillOnce(Return(&autosarPath2));
    ara::core::Vector<int16_t> funcGroupId{10, 20};
    EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetFunctionGroupStateIdsByNames(_))
        .WillRepeatedly(Return(funcGroupId));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, refProcesses()).WillRepeatedly(Return(processes_p));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefProcess_p, index())
        .Times(4)
        .WillOnce(Return(3U))
        .WillOnce(Return(0U))
        .WillOnce(Return(3U))
        .WillOnce(Return(0U));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, ruleContextKey())
        .WillRepeatedly(Return(ruleContextKey_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, checkpoints())
        .WillRepeatedly(Return(logicalCheckpoints_p));
    // Graph (indices): 1 ->  0,  2 -> 0
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p, refCheckPointIndex())
        .Times(3)
        .WillOnce(Return(1U))
        .WillOnce(Return(2U))
        .WillOnce(Return(0U));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p, isFinal())
        .Times(3)
        .WillOnce(Return(false))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p, isInitial())
        .Times(3)
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, transitions())
        .WillRepeatedly(Return(logicalTransitions_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalTransition_p, checkpointSourceIdx())
        .Times(2)
        .WillOnce(Return(0U))
        .WillOnce(Return(1U));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalTransition_p, checkpointTargetIdx())
        .Times(2)
        .WillOnce(Return(2U))
        .WillOnce(Return(2U));
    EXPECT_CALL(*supervision::s_mockGraphElement_p, addValidNextGraphElement(_)).Times(2);
    EXPECT_CALL(*supervision::s_mockLogical_p, addGraph(SizeIs(2), SizeIs(3))).Times(1);
    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(1)
        .WillOnce(Return(ruleContextKey_p->c_str()));

    // 2. Call SUT
    EXPECT_EQ(phmFlatCfgFactory->createLogicalSupervisions(logicalSupervisions, checkpointObservers, processStates),
              true);

    ASSERT_EQ(logicalSupervisions.size(), 1);
    EXPECT_THAT(logicalSupervisions[0].processTracker.k_activeFunctionGroupStates, ElementsAre(10, 20));
    EXPECT_THAT(logicalSupervisions[0].processTracker.k_refProcesses,
                ElementsAre(&(processStates[3]), &(processStates[0])));
    // TODO: Check if graph matches to configuration of FlatBuffers configuration mock

    // Clean up

    delete ruleContextKey_p;
    delete PHMFlatBuffer::s_MockPhmLogicalSupervision_p;
    delete PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p;
    delete PHMFlatBuffer::s_mockPhmRefProcess_p;
    delete PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p;
    delete PHMFlatBuffer::s_MockPhmLogicalTransition_p;
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure of logical Supervision factory for invalid function group state Id**
///
/// _`createLogicalSupervisionsInvalidFunctionGroupId`
/// :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Return value /
///                                                                          created Logical objects
/// ========= ============================================================== ==============================
/// 1         | Prepare
///           | - PhmLogicalSupervision() deliver vector with 2 elements
///           | - refFunctionGroupStates() deliver 2 elements
///           |   Simulate supervision 1 with valid FG Ids
///           |   Simulate supervision 2 with invalid FG Ids
///           | - refProcesses() deliver 2 elements
///           | - checkpoints() deliver 3 elements
///           | - transitions() deliver 2 elements
///           | - ruleContextKey() deliver "key"
/// 2         | Call createLogicalSupervisions()                             false / 0
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, createLogicalSupervisionsInvalidFunctionGroupId)
{
    PHMFlatBuffer::s_MockPhmLogicalSupervision_p = new PHMFlatBuffer::MockPhmLogicalSupervision();
    PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p = new PHMFlatBuffer::MockPhmRefFunctionGroupStates();
    PHMFlatBuffer::s_mockPhmRefProcess_p = new PHMFlatBuffer::MockPhmRefProcess();
    PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p = new PHMFlatBuffer::MockPhmLogicalCheckpoint();
    PHMFlatBuffer::s_MockPhmLogicalTransition_p = new PHMFlatBuffer::MockPhmLogicalTransition();

    // 1
    // Create FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    ara::core::Vector<supervision::Logical> logicalSupervisions;
    ara::core::Vector<ifappl::CheckpointObserver> checkpointObservers;

    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2, processCfg3, processCfg4;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);
    checkpointObservers.emplace_back("checkpointObserver1", 110U, &processStates[0]);
    checkpointObservers.emplace_back("checkpointObserver2", 120U, &processStates[0]);
    checkpointObservers.emplace_back("checkpointObserver3", 130U, &processStates[1]);

    // Prepare configured Logical Supervisions (2 supervisions)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*> supervisions{
        PHMFlatBuffer::s_MockPhmLogicalSupervision_p, PHMFlatBuffer::s_MockPhmLogicalSupervision_p};
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalSupervision*>* supervisions_p = &supervisions;
    // Prepare configured Function Group States (2 states)
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*> functionGroupStates{
        PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*>* functionGroupStates_p = &functionGroupStates;
    // Prepare configured Processes (2 processes)
    const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*> processes{PHMFlatBuffer::s_mockPhmRefProcess_p,
                                                                     PHMFlatBuffer::s_mockPhmRefProcess_p};
    const ara::core::Vector<PHMFlatBuffer::PhmRefProcess*>* processes_p = &processes;
    // Prepare configured Rule Context Key
    const ara::core::String* ruleContextKey_p = new ara::core::String("key");
    // Prepare configured PhmLogicalCheckpoints (3 PhmLogicalCheckpoints)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalCheckpoint*> logicalCheckpoints{
        PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p, PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p,
        PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p};
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalCheckpoint*>* logicalCheckpoints_p = &logicalCheckpoints;
    // Prepare configured PhmLogicalTransitions (2 PhmLogicalTransitions)
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalTransition*> logicalTransitions{
        PHMFlatBuffer::s_MockPhmLogicalTransition_p, PHMFlatBuffer::s_MockPhmLogicalTransition_p};
    const ara::core::Vector<PHMFlatBuffer::PhmLogicalTransition*>* logicalTransitions_p = &logicalTransitions;

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLogicalSupervision()).WillRepeatedly(Return(supervisions_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, refFunctionGroupStates())
        .WillRepeatedly(Return(functionGroupStates_p));
    ara::core::String autosarPath1("Package/Package/FunctionGroup/State1");
    ara::core::String autosarPath2("Package/Package/FunctionGroup/State2");
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, autosarPath())
        .Times(4)
        .WillOnce(Return(&autosarPath1))
        .WillOnce(Return(&autosarPath2))
        .WillOnce(Return(&autosarPath1))
        .WillOnce(Return(&autosarPath2));
    ara::core::Vector<int16_t> funcGrpId1{10, 20}, funcGrpId2{10, -1};
    EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetFunctionGroupStateIdsByNames(_))
        .Times(2)
        .WillOnce(Return(funcGrpId1))
        .WillOnce(Return(funcGrpId2));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, refProcesses()).WillRepeatedly(Return(processes_p));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefProcess_p, index())
        .Times(4)
        .WillOnce(Return(0U))
        .WillOnce(Return(1U))
        .WillOnce(Return(0U))
        .WillOnce(Return(1U));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, ruleContextKey())
        .WillRepeatedly(Return(ruleContextKey_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, checkpoints())
        .WillRepeatedly(Return(logicalCheckpoints_p));
    // Graph (indices): 0 ->  1,  1 -> 2
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p, refCheckPointIndex())
        .Times(3)
        .WillOnce(Return(0U))
        .WillOnce(Return(1U))
        .WillOnce(Return(2U));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p, isFinal())
        .Times(3)
        .WillOnce(Return(false))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p, isInitial())
        .Times(3)
        .WillOnce(Return(true))
        .WillOnce(Return(false))
        .WillOnce(Return(false));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalSupervision_p, transitions())
        .WillRepeatedly(Return(logicalTransitions_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalTransition_p, checkpointSourceIdx())
        .Times(2)
        .WillOnce(Return(0U))
        .WillOnce(Return(1U));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLogicalTransition_p, checkpointTargetIdx())
        .Times(2)
        .WillOnce(Return(1U))
        .WillOnce(Return(2U));
    EXPECT_CALL(*supervision::s_mockGraphElement_p, addValidNextGraphElement(_)).Times(2);
    EXPECT_CALL(*supervision::s_mockLogical_p, addGraph(SizeIs(1), SizeIs(3))).Times(1);
    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(1)
        .WillOnce(Return(ruleContextKey_p->c_str()));

    // 2
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createLogicalSupervisions(logicalSupervisions, checkpointObservers, processStates),
              false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create all necessary logical supervision worker objects"},
                       true /*permissive*/);
    ASSERT_EQ(logicalSupervisions.size(), 0);

    // Clean up
    delete ruleContextKey_p;
    delete PHMFlatBuffer::s_MockPhmLogicalSupervision_p;
    delete PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p;
    delete PHMFlatBuffer::s_mockPhmRefProcess_p;
    delete PHMFlatBuffer::s_MockPhmLogicalCheckpoint_p;
    delete PHMFlatBuffer::s_MockPhmLogicalTransition_p;
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of DeadlineSupervision objects**
///
/// _`VerifyCreateDeadlineSupervisions`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    createDeadlineSupervisions()
/// ========= ============================================================== ==============================
///     1     | Prepare FlatCfgFactory objects
///     2     | Prepare a vector of 2 process states and 6 checkpoints
///           | observers
///     3     | Valid configuration for deadline supervision                  | true
///           | Deadline sup. 1:                                              | deadlineSupervisions : 3
///           |   Name: "DeadlineSupervision_se0_Prototype0"
///           |   SourceCPIndex: 0, TargetCPIndex: 1
///           |   MinDeadline: 1 ms, MaxDeadline: 5 ms
///           |   RefProcesses: index {0, 1}
///           |   RefProcessNames: {"Process1", "Process2"}
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: 20
///           | Deadline sup. 2:
///           |   Name: "DeadlineSupervision_se0_Prototype1"
///           |   SourceCPIndex: 2, TargetCPIndex: 3
///           |   MinDeadline: 0 ms, MaxDeadline: 4 ms
///           |   RefProcesses: index {0, 1}
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: 20
///           | Deadline sup. 3:
///           |   Name: "DeadlineSupervision_se0_Prototype2"
///           |   SourceCPIndex: 4, TargetCPIndex: 5
///           |   MinDeadline: 2 ms, MaxDeadline: INFINITY ms
///           |   RefProcesses: index {0, 1}
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: 20
///     4     | Exception scenario : memory not available for creating        | false
///           | deadline supervision                                          | deadlineSupervisions : 0
///     5     | Deadline supervision vector returns a nullptr.                | true
///           | Simulated interface-only configuration (no supervisions       | deadlineSupervisions : 0
///           | configured)
///     6     | Deadline supervision vector returns an empty vector           | true
///           |                                                               | deadlineSupervisions : 0
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, VerifyCreateDeadlineSupervisions)
{
    PHMFlatBuffer::MockPhmDeadlineSupervision mockPhmDeadlineSupervision;
    PHMFlatBuffer::s_MockPhmDeadlineSupervision_p = &mockPhmDeadlineSupervision;
    PHMFlatBuffer::MockPhmCheckpointTransition mockPhmCheckpointTransition;
    PHMFlatBuffer::s_MockPhmCheckpointTransition_p = &mockPhmCheckpointTransition;
    PHMFlatBuffer::MockPhmRefProcess mockPhmRefProcess;
    PHMFlatBuffer::s_mockPhmRefProcess_p = &mockPhmRefProcess;
    PHMFlatBuffer::MockPhmRefFunctionGroupStates mockPhmRefFunctionGroupStates;
    PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p = &mockPhmRefFunctionGroupStates;

    // 1. Prepare FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    // 2. Prepare a vector of 2 process states and 4 checkpoints observers
    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);

    ara::core::Vector<ifappl::CheckpointObserver> checkpointObservers;
    checkpointObservers.emplace_back("mockCheckpointObserver0", 0U, &processStates[0]);
    checkpointObservers.emplace_back("mockCheckpointObserver1", 1U, &processStates[1]);
    checkpointObservers.emplace_back("mockCheckpointObserver2", 2U, &processStates[0]);
    checkpointObservers.emplace_back("mockCheckpointObserver3", 3U, &processStates[1]);
    checkpointObservers.emplace_back("mockCheckpointObserver4", 4U, &processStates[0]);
    checkpointObservers.emplace_back("mockCheckpointObserver5", 5U, &processStates[1]);

    // 3. Valid configuration for deadline supervision
    const ara::core::Vector<PHMFlatBuffer::PhmDeadlineSupervision*> deadlineSup{
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, PHMFlatBuffer::s_MockPhmDeadlineSupervision_p,
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmDeadlineSupervision()).WillRepeatedly(Return(&deadlineSup));

    int exptTimes = static_cast<int>(deadlineSup.size());
    const ara::core::String mockDeadlineConfigName1{"DeadlineSupervision_se0_Prototype0"};
    const ara::core::String mockDeadlineConfigName2{"DeadlineSupervision_se0_Prototype1"};
    const ara::core::String mockDeadlineConfigName3{"DeadlineSupervision_se0_Prototype2"};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, ruleContextKey())
        .Times(exptTimes)
        .WillOnce(Return(&mockDeadlineConfigName1))
        .WillOnce(Return(&mockDeadlineConfigName2))
        .WillOnce(Return(&mockDeadlineConfigName3));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, maxDeadline())
        .Times(exptTimes + 2)
        .WillOnce(Return(5))
        .WillOnce(Return(5))
        .WillOnce(Return(4))
        .WillOnce(Return(4))
        .WillOnce(Return(INFINITY));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, minDeadline())
        .Times(exptTimes)
        .WillOnce(Return(1))
        .WillOnce(Return(0))
        .WillOnce(Return(2));
    // Following call considers minDeadline() and maxDeadline()
    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertMilliSecToNanoSec(_))
        .Times((2 * exptTimes) - 1)
        .WillOnce(Return(1000000))
        .WillOnce(Return(5000000))
        .WillOnce(Return(0))
        .WillOnce(Return(4000000))
        .WillOnce(Return(2000000));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, checkpointTransition())
        .Times(exptTimes * 2)
        .WillRepeatedly(Return(PHMFlatBuffer::s_MockPhmCheckpointTransition_p));
    ara::core::Vector<PHMFlatBuffer::PhmRefProcess*> refProcessesResult{PHMFlatBuffer::s_mockPhmRefProcess_p,
                                                                        PHMFlatBuffer::s_mockPhmRefProcess_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, refProcesses())
        .WillRepeatedly(Return(&refProcessesResult));

    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*> refStates{
        PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, refFunctionGroupStates())
        .WillRepeatedly(Return(&refStates));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmCheckpointTransition_p, refSourceCPIndex())
        .Times(exptTimes)
        .WillOnce(Return(0))
        .WillOnce(Return(2))
        .WillOnce(Return(4));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmCheckpointTransition_p, refTargetCPIndex())
        .Times(exptTimes)
        .WillOnce(Return(1))
        .WillOnce(Return(3))
        .WillOnce(Return(5));

    ara::core::String state1AutosarPath("Package/Package/FunctionGroup/State1");
    ara::core::String state2AutosarPath("Package/Package/FunctionGroup/State2");
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, autosarPath())
        .Times(exptTimes * 2)
        .WillOnce(Return(&state1AutosarPath))
        .WillOnce(Return(&state2AutosarPath))
        .WillOnce(Return(&state1AutosarPath))
        .WillOnce(Return(&state2AutosarPath))
        .WillOnce(Return(&state1AutosarPath))
        .WillOnce(Return(&state2AutosarPath));
    ara::core::Vector<int16_t> funcGroupId{10, 20};
    EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetFunctionGroupStateIdsByNames(_))
        .WillRepeatedly(Return(funcGroupId));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefProcess_p, index())
        .Times(exptTimes * 4)
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0))
        .WillOnce(Return(1));

    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(exptTimes)
        .WillRepeatedly(Return("Deadline Config name"));

    ara::core::Vector<supervision::Deadline> deadlineSupervisions;
    EXPECT_EQ(phmFlatCfgFactory->createDeadlineSupervisions(deadlineSupervisions, checkpointObservers, processStates),
              true);
    EXPECT_EQ(deadlineSupervisions.size(), 3);

    // 4. Exception scenario : memory not available for creating deadline supervision
    const ara::core::Vector<PHMFlatBuffer::PhmDeadlineSupervision*> deadlineSupMultiple{
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, PHMFlatBuffer::s_MockPhmDeadlineSupervision_p,
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, PHMFlatBuffer::s_MockPhmDeadlineSupervision_p,
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, PHMFlatBuffer::s_MockPhmDeadlineSupervision_p,
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, PHMFlatBuffer::s_MockPhmDeadlineSupervision_p,
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, PHMFlatBuffer::s_MockPhmDeadlineSupervision_p,
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, PHMFlatBuffer::s_MockPhmDeadlineSupervision_p};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmDeadlineSupervision())
        .WillRepeatedly(Return(&deadlineSupMultiple));

    s_mockNewfailNewOperation = true;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Deadline) * 12;

    deadlineSupervisions.clear();
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createDeadlineSupervisions(deadlineSupervisions, checkpointObservers, processStates),
              false);
    logCheck.expectLog(
        __LINE__, {"ERROR", "Could not create all necessary deadline supervision worker objects", "std::bad_alloc"},
        true /*permissive*/);
    EXPECT_EQ(deadlineSupervisions.size(), 0);
    s_mockNewfailNewOperation = false;

    // 5. Deadline supervision vector returns a nullptr
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmDeadlineSupervision()).WillRepeatedly(Return(nullptr));

    deadlineSupervisions.clear();
    EXPECT_EQ(phmFlatCfgFactory->createDeadlineSupervisions(deadlineSupervisions, checkpointObservers, processStates),
              true);
    EXPECT_EQ(deadlineSupervisions.size(), 0);

    // 6. Deadline supervision vector returns an empty list
    const ara::core::Vector<PHMFlatBuffer::PhmDeadlineSupervision*> emptyList{};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmDeadlineSupervision()).WillRepeatedly(Return(&emptyList));

    deadlineSupervisions.clear();
    EXPECT_EQ(phmFlatCfgFactory->createDeadlineSupervisions(deadlineSupervisions, checkpointObservers, processStates),
              true);
    EXPECT_EQ(deadlineSupervisions.size(), 0);
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure of DeadlineSupervision objects for invalid function group state Id**
///
/// _`VerifyCreateDeadlineSupervisionsInvalidFunctionGroupId`
/// :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    createDeadlineSupervisions()
/// ========= ============================================================== ==============================
///     1     | Prepare FlatCfgFactory objects and vector of 2 process
///           | states and 4 checkpoints observers
///     2     | Simulate valid function group state Id for following         | false
///           | configuration:                                               | deadlineSupervisions : 0
///           |   Name: "DeadlineSupervision_se0_Prototype0"
///           |   SourceCPIndex: 0, TargetCPIndex: 1
///           |   MinDeadline: 1 ms, MaxDeadline: 5 ms
///           |   RefProcesses: index {0, 1}
///           |   RefProcessNames: {"Process1", "Process2"}
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: 20
///           | Simulate invalid function group state Id for following
///           | configuration:
///           |   Name: "DeadlineSupervision_se0_Prototype1"
///           |   SourceCPIndex: 2, TargetCPIndex: 3
///           |   MinDeadline: 2 ms, MaxDeadline: 4 ms
///           |   RefProcesses: index {0, 1}
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State1"
///           |   Function Group Id: 10
///           |   FunctionGroupState: "Package/Package/FunctionGroup/State2"
///           |   Function Group Id: -1
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, VerifyCreateDeadlineSupervisionsInvalidFunctionGroupId)
{
    PHMFlatBuffer::MockPhmDeadlineSupervision mockPhmDeadlineSupervision;
    PHMFlatBuffer::s_MockPhmDeadlineSupervision_p = &mockPhmDeadlineSupervision;
    PHMFlatBuffer::MockPhmCheckpointTransition mockPhmCheckpointTransition;
    PHMFlatBuffer::s_MockPhmCheckpointTransition_p = &mockPhmCheckpointTransition;
    PHMFlatBuffer::MockPhmRefProcess mockPhmRefProcess;
    PHMFlatBuffer::s_mockPhmRefProcess_p = &mockPhmRefProcess;
    PHMFlatBuffer::MockPhmRefFunctionGroupStates mockPhmRefFunctionGroupStates;
    PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p = &mockPhmRefFunctionGroupStates;

    // 1
    auto phmFlatCfgFactory = createInitializedFactory();

    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);

    ara::core::Vector<ifappl::CheckpointObserver> checkpointObservers;
    checkpointObservers.emplace_back("mockCheckpointObserver0", 0U, &processStates[0]);
    checkpointObservers.emplace_back("mockCheckpointObserver1", 1U, &processStates[1]);
    checkpointObservers.emplace_back("mockCheckpointObserver2", 2U, &processStates[0]);
    checkpointObservers.emplace_back("mockCheckpointObserver3", 3U, &processStates[1]);

    // 2
    const ara::core::Vector<PHMFlatBuffer::PhmDeadlineSupervision*> deadlineSup{
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, PHMFlatBuffer::s_MockPhmDeadlineSupervision_p,
        PHMFlatBuffer::s_MockPhmDeadlineSupervision_p};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmDeadlineSupervision()).WillRepeatedly(Return(&deadlineSup));

    const ara::core::String mockDeadlineConfigName1{"DeadlineSupervision_se0_Prototype0"};
    const ara::core::String mockDeadlineConfigName2{"DeadlineSupervision_se0_Prototype1"};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, ruleContextKey())
        .Times(2)
        .WillOnce(Return(&mockDeadlineConfigName1))
        .WillOnce(Return(&mockDeadlineConfigName2));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, maxDeadline())
        .Times(4)
        .WillOnce(Return(5))
        .WillOnce(Return(5))
        .WillOnce(Return(4))
        .WillOnce(Return(4));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, minDeadline())
        .Times(2)
        .WillOnce(Return(1))
        .WillOnce(Return(2));
    // Following call considers minDeadline() and maxDeadline()
    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertMilliSecToNanoSec(_))
        .Times(4)
        .WillOnce(Return(1000000))
        .WillOnce(Return(5000000))
        .WillOnce(Return(2000000))
        .WillOnce(Return(4000000));

    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStates*> refStates{
        PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, refFunctionGroupStates())
        .WillRepeatedly(Return(&refStates));

    ara::core::String state1AutosarPath("Package/Package/FunctionGroup/State1");
    ara::core::String state2AutosarPath("Package/Package/FunctionGroup/State2");
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStates_p, autosarPath())
        .Times(4)
        .WillOnce(Return(&state1AutosarPath))
        .WillOnce(Return(&state2AutosarPath))
        .WillOnce(Return(&state1AutosarPath))
        .WillOnce(Return(&state2AutosarPath));

    ara::core::Vector<int16_t> funcGrpId1{10, 20}, funcGrpId2{10, -1};
    EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetFunctionGroupStateIdsByNames(_))
        .Times(2)
        .WillOnce(Return(funcGrpId1))
        .WillOnce(Return(funcGrpId2));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, checkpointTransition())
        .Times(2)
        .WillRepeatedly(Return(PHMFlatBuffer::s_MockPhmCheckpointTransition_p));
    ara::core::Vector<PHMFlatBuffer::PhmRefProcess*> refProcessesResult{PHMFlatBuffer::s_mockPhmRefProcess_p,
                                                                        PHMFlatBuffer::s_mockPhmRefProcess_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmDeadlineSupervision_p, refProcesses())
        .WillRepeatedly(Return(&refProcessesResult));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmCheckpointTransition_p, refSourceCPIndex()).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmCheckpointTransition_p, refTargetCPIndex()).Times(1).WillOnce(Return(1));

    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefProcess_p, index())
        .Times(4)
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0))
        .WillOnce(Return(1));

    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(1)
        .WillRepeatedly(Return("Deadline Config name"));

    ara::core::Vector<supervision::Deadline> deadlineSupervisions;
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createDeadlineSupervisions(deadlineSupervisions, checkpointObservers, processStates),
              false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create all necessary deadline supervision worker objects"},
                       true /*permissive*/);
    EXPECT_EQ(deadlineSupervisions.size(), 0);
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of LocalSupervision objects**
///
/// _`VerifyCreateLocalSupervisions`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    createLocalSupervisions()
/// ========= ============================================================== ==============================
///     1     | Prepare FlatCfgFactory objects
///     2     | Prepare a vector of alive, deadline, logical supervisions
///     3     | Valid Configuration for Local Supervision                     | true
///           | Local sup. 1:                                                 | localSupervisions : 2
///           | Name: "LocalSupervision1"
///           | Alive sup. reference index: "0"
///           | Deadline sup. reference index: "0"
///           | Logical sup. reference index: "0"
///           | Local sup. 2:
///           | Name: "LocalSupervision2"
///           | Alive sup. reference index: "0"
///           | Deadline sup. reference index: "0"
///           | Logical sup. reference index: "0"
///     4     | Exception scenario : memory not available for creating        | false
///           | local supervision                                             | localSupervisions : 0
///     5     | Local supervision returns a nullptr.                          | false
///           | Simulated interface-only configuration (no supervisions       | localSupervisions : 0
///           | configured)
///     6     | Local supervision returns an empty list                       | true
///           | Simulated interface-only configuration (no supervisions       | localSupervisions : 0
///           | configured)
///     7     | Local Supervision with 0 alive, 0 deadline supervisions       | true
///           | and 0 logical supervisions attached                           | localSupervisions : 2
///     8     | Local Supervision with invalid container for alive,           | true
///           | deadline and logical supervisions                             | localSupervisions : 2
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, VerifyCreateLocalSupervisions)
{

    // 1. Prepare FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    // 2. Prepare a vector of alive, deadline supervision and logical supervision
    ara::core::Vector<supervision::Alive> aliveSupervisions;
    aliveSupervisions.emplace_back(*supervision::getAliveCfg());
    ara::core::Vector<supervision::Deadline> deadlineSupervisions;
    deadlineSupervisions.emplace_back(*supervision::getDeadlineCfg());
    ara::core::Vector<supervision::Logical> logicalSupervisions;
    logicalSupervisions.emplace_back(*supervision::getLogicalCfg());

    // 3. Valid Configuration for Local Supervision
    ara::core::Vector<supervision::Local> localSupervisions;
    PHMFlatBuffer::s_MockPhmLocalSupervision_p = new PHMFlatBuffer::MockPhmLocalSupervision();

    const ara::core::Vector<PHMFlatBuffer::PhmLocalSupervision*> localSup{PHMFlatBuffer::s_MockPhmLocalSupervision_p,
                                                                          PHMFlatBuffer::s_MockPhmLocalSupervision_p};
    int exptTimes = static_cast<int>(localSup.size());
    const ara::core::Vector<PHMFlatBuffer::PhmLocalSupervision*>* localSup_p = &localSup;

    PHMFlatBuffer::s_MockPhmRefAliveSupervision_p = new PHMFlatBuffer::MockPhmRefAliveSupervision();
    const ara::core::Vector<PHMFlatBuffer::PhmRefAliveSupervision*> phmRefAliveSupervisions{
        PHMFlatBuffer::s_MockPhmRefAliveSupervision_p};
    int numberOfAliveSupervisions = static_cast<int>(phmRefAliveSupervisions.size());

    PHMFlatBuffer::s_MockPhmRefDeadlineSupervision_p = new PHMFlatBuffer::MockPhmRefDeadlineSupervision();
    const ara::core::Vector<PHMFlatBuffer::PhmRefDeadlineSupervision*> refDeadlineSupervisions{
        PHMFlatBuffer::s_MockPhmRefDeadlineSupervision_p};
    int numberOfDeadlineSupervisions = static_cast<int>(refDeadlineSupervisions.size());

    PHMFlatBuffer::s_MockPhmRefLogicalSupervision_p = new PHMFlatBuffer::MockPhmRefLogicalSupervision();
    const ara::core::Vector<PHMFlatBuffer::PhmRefLogicalSupervision*> refLogicalSupervisions{
        PHMFlatBuffer::s_MockPhmRefLogicalSupervision_p};
    int numberOfLogicalSupervisions = static_cast<int>(refLogicalSupervisions.size());

    const ara::core::String localSupName1{"LocalSupervision1"};
    const ara::core::String localSupName2{"LocalSupervision2"};

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLocalSupervision()).WillRepeatedly(Return(localSup_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, ruleContextKey())
        .Times(exptTimes)
        .WillOnce(Return(&localSupName1))
        .WillOnce(Return(&localSupName2));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, PhmRefAliveSupervision())
        .WillRepeatedly(Return(&phmRefAliveSupervisions));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmRefAliveSupervision_p, refAliveSupervisionIdx())
        .Times(exptTimes * numberOfAliveSupervisions)
        .WillOnce(Return(0U))
        .WillOnce(Return(0U));
    EXPECT_CALL(*supervision::s_mockLocal_p, registerCheckpointSupervision(_))
        .Times(exptTimes * (numberOfAliveSupervisions + numberOfDeadlineSupervisions + numberOfLogicalSupervisions));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, PhmRefDeadlineSupervision())
        .WillRepeatedly(Return(&refDeadlineSupervisions));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmRefDeadlineSupervision_p, refDeadlineSupervisionIdx())
        .Times(exptTimes * static_cast<int>(refDeadlineSupervisions.size()))
        .WillOnce(Return(0U))
        .WillOnce(Return(0U));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, PhmRefLogicalSupervision())
        .WillRepeatedly(Return(&refLogicalSupervisions));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmRefLogicalSupervision_p, refLogicalSupervisionIdx())
        .Times(exptTimes * static_cast<int>(refLogicalSupervisions.size()))
        .WillOnce(Return(0U))
        .WillOnce(Return(0U));

    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(exptTimes)
        .WillRepeatedly(Return("Local Config name"));

    EXPECT_EQ(phmFlatCfgFactory->createLocalSupervisions(localSupervisions, aliveSupervisions, deadlineSupervisions,
                                                         logicalSupervisions),
              true);
    EXPECT_EQ(localSupervisions.size(), exptTimes);
    localSupervisions.clear();

    // 4. Exception scenario : memory not available for creating local supervision
    const ara::core::Vector<PHMFlatBuffer::PhmLocalSupervision*> localSupMultiple{
        PHMFlatBuffer::s_MockPhmLocalSupervision_p, PHMFlatBuffer::s_MockPhmLocalSupervision_p,
        PHMFlatBuffer::s_MockPhmLocalSupervision_p, PHMFlatBuffer::s_MockPhmLocalSupervision_p,
        PHMFlatBuffer::s_MockPhmLocalSupervision_p, PHMFlatBuffer::s_MockPhmLocalSupervision_p,
        PHMFlatBuffer::s_MockPhmLocalSupervision_p, PHMFlatBuffer::s_MockPhmLocalSupervision_p,
        PHMFlatBuffer::s_MockPhmLocalSupervision_p};
    exptTimes = static_cast<int>(localSupMultiple.size());
    const ara::core::Vector<PHMFlatBuffer::PhmLocalSupervision*>* localSupMultiple_p = &localSupMultiple;

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLocalSupervision()).WillRepeatedly(Return(localSupMultiple_p));

    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Local) * exptTimes;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0;
    s_mockNewfailNewOperation = true;
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createLocalSupervisions(localSupervisions, aliveSupervisions, deadlineSupervisions,
                                                         logicalSupervisions),
              false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create local supervision worker objects", "std::bad_alloc"},
                       true /*permissive*/);
    s_mockNewfailNewOperation = false;
    localSupervisions.clear();

    // 5. Local supervision returns a nullptr
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLocalSupervision()).WillRepeatedly(Return(nullptr));
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createLocalSupervisions(localSupervisions, aliveSupervisions, deadlineSupervisions,
                                                         logicalSupervisions),
              false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create all necessary local supervision worker objects"},
                       true /*permissive*/);
    EXPECT_EQ(localSupervisions.size(), 0);
    localSupervisions.clear();

    // 6. Local supervision returns an empty list
    const ara::core::Vector<PHMFlatBuffer::PhmLocalSupervision*> emptyLocals{};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLocalSupervision()).WillRepeatedly(Return(&emptyLocals));
    EXPECT_EQ(phmFlatCfgFactory->createLocalSupervisions(localSupervisions, aliveSupervisions, deadlineSupervisions,
                                                         logicalSupervisions),
              true);
    EXPECT_EQ(localSupervisions.size(), 0);
    localSupervisions.clear();

    // 7. Local Supervision with 0 deadline supervisions, 0 alive supervisions and 0 logical supervisions
    const ara::core::Vector<PHMFlatBuffer::PhmRefDeadlineSupervision*> refDeadlineSupervisionEmpty;
    const ara::core::Vector<PHMFlatBuffer::PhmRefAliveSupervision*> phmRefAliveSupervisionsEmpty;
    const ara::core::Vector<PHMFlatBuffer::PhmRefLogicalSupervision*> phmRefLogicalSupervisionsEmpty;

    exptTimes = static_cast<int>(localSup.size());
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLocalSupervision()).WillRepeatedly(Return(localSup_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, ruleContextKey())
        .Times(exptTimes)
        .WillOnce(Return(&localSupName1))
        .WillOnce(Return(&localSupName2));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, PhmRefDeadlineSupervision())
        .WillRepeatedly(Return(&refDeadlineSupervisionEmpty));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, PhmRefAliveSupervision())
        .WillRepeatedly(Return(&phmRefAliveSupervisionsEmpty));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, PhmRefLogicalSupervision())
        .WillRepeatedly(Return(&phmRefLogicalSupervisionsEmpty));

    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(exptTimes)
        .WillRepeatedly(Return("Local Config name"));

    EXPECT_EQ(phmFlatCfgFactory->createLocalSupervisions(localSupervisions, aliveSupervisions, deadlineSupervisions,
                                                         logicalSupervisions),
              true);
    EXPECT_EQ(localSupervisions.size(), exptTimes);
    localSupervisions.clear();

    // 8. Local Supervision with invalid container for deadline supervisions, alive supervisions and logical supervision
    exptTimes = static_cast<int>(localSup.size());
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmLocalSupervision()).WillRepeatedly(Return(localSup_p));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, ruleContextKey())
        .Times(exptTimes)
        .WillOnce(Return(&localSupName1))
        .WillOnce(Return(&localSupName2));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, PhmRefDeadlineSupervision())
        .WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, PhmRefAliveSupervision()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmLocalSupervision_p, PhmRefLogicalSupervision())
        .WillRepeatedly(Return(nullptr));

    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(exptTimes)
        .WillRepeatedly(Return("Local Config name"));

    EXPECT_EQ(phmFlatCfgFactory->createLocalSupervisions(localSupervisions, aliveSupervisions, deadlineSupervisions,
                                                         logicalSupervisions),
              true);
    EXPECT_EQ(localSupervisions.size(), exptTimes);
    localSupervisions.clear();

    aliveSupervisions.clear();
    deadlineSupervisions.clear();
    logicalSupervisions.clear();
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of GlobalSupervision objects**
///
/// _`VerifyCreateGlobalSupervisions`
///
/// ========= ================================================================ ==============================
/// Test Step Description                                                      createGlobalSupervisions()
/// ========= ================================================================ ==============================
///     1     | Prepare FlatCfgFactory objects
///     2     | Creation of 2 process states
///     3     | Creation of 2 local supervision objects
///     4     | Valid Configuration for Global Supervision                     | true
///           | Global 1:                                                      | globalSupervisions : 2
///           |   Name "GlobalSupervision1"
///           |   Local Supervision reference index: 0
///           |   FGState: "Package/FunctionGroup/State1" tolerance: 0ms
///           |   Function Group Id: 10
///           |   FGState: "Package/FunctionGroup/State2" tolerance: 10ms
///           |   Function Group Id: 20
///           |   RefProcesses: index {0, 1}
///           | Global 2: Name "GlobalSupervision2"
///           |   Name "GlobalSupervision1"
///           |   Local Supervision reference index: 1
///           |   FGState: "Package/FunctionGroup/State1" tolerance: 1000ms
///           |   Function Group Id: 10
///           |   FGState: "Package/FunctionGroup/State2" tolerance: infinity
///           |   Function Group Id: 20
///           |   RefProcesses: index {0, 1}
///     5     | Exception scenario : memory not available for creating         | false
///           | global supervision                                             | globalSupervisions : 0
///     6     | Global supervision returns a nullptr.                          | false
///           | Simulated interface-only configuration (no supervisions        | globalSupervisions : 0
///           | configured)
///     7     | Global supervision returns an empty list                       | true
///           | Simulated interface-only configuration (no supervisions        | globalSupervisions : 0
///           | configured)
/// ========= ================================================================ ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, VerifyCreateGlobalSupervisions)
{
    PHMFlatBuffer::MockPhmGlobalSupervision mockPhmGlobalSupervision;
    PHMFlatBuffer::s_MockPhmGlobalSupervision_p = &mockPhmGlobalSupervision;
    PHMFlatBuffer::MockPhmGlobalSupervisionLocalRef mockPhmGlobalSupervisionLocalRef;
    PHMFlatBuffer::s_MockPhmGlobalSupervisionLocalRef_p = &mockPhmGlobalSupervisionLocalRef;
    PHMFlatBuffer::MockPhmRefProcess mockPhmRefProcess;
    PHMFlatBuffer::s_mockPhmRefProcess_p = &mockPhmRefProcess;
    PHMFlatBuffer::MockPhmRefFunctionGroupStatesGlobal mockPhmRefFunctionGroupStatesGlobal;
    PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p = &mockPhmRefFunctionGroupStatesGlobal;

    // 1. Prepare FlatCfgFactory object
    auto phmFlatCfgFactory = createInitializedFactory();

    // 2. Creation of 2 process states
    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);

    // 3. Creation of 2 local supervision objects
    supervision::LocalSupervisionCfg localSupervisionCfg;
    ara::core::Vector<supervision::Local> localSupervisions;
    localSupervisions.emplace_back(localSupervisionCfg);
    localSupervisions.emplace_back(localSupervisionCfg);

    // 4. Valid Configuration for Global Supervision
    const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervision*> globalSup{
        PHMFlatBuffer::s_MockPhmGlobalSupervision_p, PHMFlatBuffer::s_MockPhmGlobalSupervision_p};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmGlobalSupervision()).WillRepeatedly(Return(&globalSup));

    int exptTimes = static_cast<int>(globalSup.size());
    const ara::core::String globalSupName1{"GlobalSupervision1"};
    const ara::core::String globalSupName2{"GlobalSupervision2"};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervision_p, ruleContextKey())
        .Times(exptTimes)
        .WillOnce(Return(&globalSupName1))
        .WillOnce(Return(&globalSupName2));
    const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervisionLocalRef*> globalSupervisionLocalRefs{
        PHMFlatBuffer::s_MockPhmGlobalSupervisionLocalRef_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervision_p, localSupervision())
        .WillRepeatedly(Return(&globalSupervisionLocalRefs));

    ara::core::Vector<PHMFlatBuffer::PhmRefProcess*> refProcess{PHMFlatBuffer::s_mockPhmRefProcess_p,
                                                                PHMFlatBuffer::s_mockPhmRefProcess_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervision_p, refProcesses()).WillRepeatedly(Return(&refProcess));
    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStatesGlobal*> refStates{
        PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p, PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervision_p, refFunctionGroupStates())
        .WillRepeatedly(Return(&refStates));

    int numberOfLocalRef = static_cast<int>(globalSupervisionLocalRefs.size());
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervisionLocalRef_p, refLocalSupervisionIndex())
        .Times(exptTimes * numberOfLocalRef)
        .WillOnce(Return(0))
        .WillOnce(Return(1));

    ara::core::String state1AutosarPath("Package/FunctionGroup/State1");
    ara::core::String state2AutosarPath("Package/FunctionGroup/State2");
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p, autosarPath())
        .Times(exptTimes * 2)
        .WillOnce(Return(&state1AutosarPath))
        .WillOnce(Return(&state2AutosarPath))
        .WillOnce(Return(&state1AutosarPath))
        .WillOnce(Return(&state2AutosarPath));
    ara::core::Vector<int16_t> funcGroupId{10, 20};
    EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetFunctionGroupStateIdsByNames(_))
        .WillRepeatedly(Return(funcGroupId));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p, expiredSupervisionTolerance())
        .Times(exptTimes * 2)
        .WillOnce(Return(0.0 * 1000))
        .WillOnce(Return(0.01 * 1000))
        .WillOnce(Return(1.00 * 1000))
        .WillOnce(Return(INFINITY));
    // Following call considers supervisionCycle() and expiredSupervisionTolerance()
    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertMilliSecToNanoSec(_))
        .Times((2 * exptTimes) - 1)
        .WillOnce(Return(0))
        .WillOnce(Return(10 * 1000 * 1000))
        .WillOnce(Return(100 * 1000 * 1000));

    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefProcess_p, index())
        .Times(exptTimes * 2)
        .WillOnce(Return(0))
        .WillOnce(Return(1))
        .WillOnce(Return(0))
        .WillOnce(Return(1));

    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(exptTimes)
        .WillRepeatedly(Return("Global Config name"));

    EXPECT_CALL(*supervision::s_mockGlobal_p, registerLocalSupervision(_)).Times(exptTimes * numberOfLocalRef);

    ara::core::Vector<supervision::Global> globalSupervisions;
    EXPECT_EQ(phmFlatCfgFactory->createGlobalSupervisions(globalSupervisions, localSupervisions, processStates), true);
    EXPECT_EQ(globalSupervisions.size(), 2);

    // 5. Exception scenario : memory not available for creating global supervision
    const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervision*> globalSupMultiple{
        PHMFlatBuffer::s_MockPhmGlobalSupervision_p, PHMFlatBuffer::s_MockPhmGlobalSupervision_p,
        PHMFlatBuffer::s_MockPhmGlobalSupervision_p, PHMFlatBuffer::s_MockPhmGlobalSupervision_p,
        PHMFlatBuffer::s_MockPhmGlobalSupervision_p};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmGlobalSupervision()).WillRepeatedly(Return(&globalSupMultiple));

    exptTimes = static_cast<int>(globalSupMultiple.size());
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Global) * exptTimes;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0;
    s_mockNewfailNewOperation = true;

    globalSupervisions.clear();
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createGlobalSupervisions(globalSupervisions, localSupervisions, processStates), false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create all necessary global supervision", "std::bad_alloc"},
                       true /*permissive*/);
    EXPECT_EQ(globalSupervisions.size(), 0);
    s_mockNewfailNewOperation = false;

    // 6. Global supervision returns a nullptr
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmGlobalSupervision()).WillRepeatedly(Return(nullptr));

    globalSupervisions.clear();
    EXPECT_EQ(phmFlatCfgFactory->createGlobalSupervisions(globalSupervisions, localSupervisions, processStates), false);
    EXPECT_EQ(globalSupervisions.size(), 0);

    // 7. Global supervision returns an empty list
    const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervision*> emptyGlobals{};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmGlobalSupervision()).WillRepeatedly(Return(&emptyGlobals));
    globalSupervisions.clear();
    EXPECT_EQ(phmFlatCfgFactory->createGlobalSupervisions(globalSupervisions, localSupervisions, processStates), true);
    EXPECT_EQ(globalSupervisions.size(), 0);
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify failure of GlobalSupervision objects for invalid function group state Id**
///
/// _`VerifyCreateGlobalSupervisionsInvalidFunctionGroupId`
/// :need:`SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038`
///
/// ========= ================================================================ ==============================
/// Test Step Description                                                      createGlobalSupervisions()
/// ========= ================================================================ ==============================
///     1     | Prepare FlatCfgFactory objects and 2 process states and
///           | 2 local supervision objects
///     2     | Simulate valid function group state Id for following           | false
///           | configuration:                                                 | globalSupervisions : 0
///           |   Name "GlobalSupervision1"
///           |   Local Supervision reference index: 0
///           |   FGState: "Package/FunctionGroup/State1" tolerance: 0ms
///           |   Function Group Id: 10
///           |   FGState: "Package/FunctionGroup/State2" tolerance: 10ms
///           |   Function Group Id: 20
///           |   RefProcesses: index {0, 1}
///           | Simulate invalid function group state Id for following
///           | configuration:
///           |   Name "GlobalSupervision2"
///           |   Local Supervision reference index: 1
///           |   FGState: "Package/FunctionGroup/State1" tolerance: 1000ms
///           |   Function Group Id: 10
///           |   FGState: "Package/FunctionGroup/State2" tolerance: infinity
///           |   Function Group Id: -1
///           |   RefProcesses: index {0, 1}
/// ========= ================================================================ ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, VerifyCreateGlobalSupervisionsInvalidFunctionGroupId)
{
    PHMFlatBuffer::MockPhmGlobalSupervision mockPhmGlobalSupervision;
    PHMFlatBuffer::s_MockPhmGlobalSupervision_p = &mockPhmGlobalSupervision;
    PHMFlatBuffer::MockPhmGlobalSupervisionLocalRef mockPhmGlobalSupervisionLocalRef;
    PHMFlatBuffer::s_MockPhmGlobalSupervisionLocalRef_p = &mockPhmGlobalSupervisionLocalRef;
    PHMFlatBuffer::MockPhmRefProcess mockPhmRefProcess;
    PHMFlatBuffer::s_mockPhmRefProcess_p = &mockPhmRefProcess;
    PHMFlatBuffer::MockPhmRefFunctionGroupStatesGlobal mockPhmRefFunctionGroupStatesGlobal;
    PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p = &mockPhmRefFunctionGroupStatesGlobal;

    // 1
    auto phmFlatCfgFactory = createInitializedFactory();

    ara::core::Vector<ifexm::ProcessState> processStates;
    ifexm::ProcessCfg processCfg1, processCfg2;
    processCfg1.processShortName = "Process1";
    processCfg1.processId = 1;
    processCfg2.processShortName = "Process2";
    processCfg2.processId = 2;
    processStates.emplace_back(processCfg1);
    processStates.emplace_back(processCfg2);

    supervision::LocalSupervisionCfg localSupervisionCfg;
    ara::core::Vector<supervision::Local> localSupervisions;
    localSupervisions.emplace_back(localSupervisionCfg);
    localSupervisions.emplace_back(localSupervisionCfg);

    // 2
    const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervision*> globalSup{
        PHMFlatBuffer::s_MockPhmGlobalSupervision_p, PHMFlatBuffer::s_MockPhmGlobalSupervision_p};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmGlobalSupervision()).WillRepeatedly(Return(&globalSup));

    const ara::core::String globalSupName1{"GlobalSupervision1"};
    const ara::core::String globalSupName2{"GlobalSupervision2"};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervision_p, ruleContextKey())
        .Times(2)
        .WillOnce(Return(&globalSupName1))
        .WillOnce(Return(&globalSupName2));

    const ara::core::Vector<PHMFlatBuffer::PhmGlobalSupervisionLocalRef*> globalSupervisionLocalRefs{
        PHMFlatBuffer::s_MockPhmGlobalSupervisionLocalRef_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervision_p, localSupervision())
        .WillRepeatedly(Return(&globalSupervisionLocalRefs));

    ara::core::Vector<PHMFlatBuffer::PhmRefProcess*> refProcess{PHMFlatBuffer::s_mockPhmRefProcess_p,
                                                                PHMFlatBuffer::s_mockPhmRefProcess_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervision_p, refProcesses()).WillRepeatedly(Return(&refProcess));
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p, expiredSupervisionTolerance())
        .Times(4)
        .WillOnce(Return(100))
        .WillOnce(Return(200))
        .WillOnce(Return(300))
        .WillOnce(Return(400));
    // Following call considers supervisionCycle() and expiredSupervisionTolerance()
    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertMilliSecToNanoSec(_))
        .Times(4)
        .WillOnce(Return(100 * 1000 * 1000))
        .WillOnce(Return(200 * 1000 * 1000))
        .WillOnce(Return(300 * 1000 * 1000))
        .WillOnce(Return(400 * 1000 * 1000));

    const ara::core::Vector<PHMFlatBuffer::PhmRefFunctionGroupStatesGlobal*> refStates{
        PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p, PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p};
    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervision_p, refFunctionGroupStates())
        .WillRepeatedly(Return(&refStates));

    ara::core::String state1AutosarPath("Package/FunctionGroup/State1");
    ara::core::String state2AutosarPath("Package/FunctionGroup/State2");
    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefFunctionGroupStatesGlobal_p, autosarPath())
        .Times(4)
        .WillOnce(Return(&state1AutosarPath))
        .WillOnce(Return(&state2AutosarPath))
        .WillOnce(Return(&state1AutosarPath))
        .WillOnce(Return(&state2AutosarPath));

    ara::core::Vector<int16_t> funcGroupId1{10, 20}, funcGroupId2{10, -1};
    EXPECT_CALL(*exm::psc::s_mockProcessDataBaseClient_p, GetFunctionGroupStateIdsByNames(_))
        .Times(2)
        .WillOnce(Return(funcGroupId1))
        .WillOnce(Return(funcGroupId2));

    EXPECT_CALL(*PHMFlatBuffer::s_MockPhmGlobalSupervisionLocalRef_p, refLocalSupervisionIndex())
        .Times(1)
        .WillOnce(Return(0));

    EXPECT_CALL(*PHMFlatBuffer::s_mockPhmRefProcess_p, index()).Times(2).WillOnce(Return(0)).WillOnce(Return(1));
    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName()).Times(1).WillOnce(Return("Global Config name"));
    EXPECT_CALL(*supervision::s_mockGlobal_p, registerLocalSupervision(_)).Times(1);

    ara::core::Vector<supervision::Global> globalSupervisions;
    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createGlobalSupervisions(globalSupervisions, localSupervisions, processStates), false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create all necessary global supervision"}, true
                       /*permissive*/);
    EXPECT_EQ(globalSupervisions.size(), 0);
}

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of recovery notification objects**
///
/// _`VerifyCreateRecoveryNotifications`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    createRecoveryNotifications()
/// ========= ============================================================== ==============================
///     1     Notification configuration is created and linked to Global
///           supervision successfully.                                         true
///     2     Recovery notification is not configured.                          true
///           PhmRecoveryNotification() returns nullptr
///     3     Recovery notification is not configured.                          true
///           PhmRecoveryNotification() returns empty list
///     4     Exception due to failure in memory allocation for
///           Recovery notification                                             false
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, VerifyCreateRecoveryNotifications)
{

    auto phmFlatCfgFactory = createInitializedFactory();

    ara::core::Vector<recovery::Notification> notifications;

    ara::core::Vector<supervision::Global> globals;
    ara::core::Vector<int16_t> refFunctionGroupStatesIds;
    ara::core::Vector<timers::NanoSecondType> tolerances;
    supervision::GlobalSupervisionCfg globalConfig1(refFunctionGroupStatesIds, tolerances);
    supervision::GlobalSupervisionCfg globalConfig2(refFunctionGroupStatesIds, tolerances);
    globals.emplace_back(globalConfig1);
    globals.emplace_back(globalConfig2);

    // TEST 1: Positive Test - Successful creation of Recovery Notifications and linking to Global Supervision
    // RecoveryNotification
    PHMFlatBuffer::s_MockRecoveryNotification_p = new PHMFlatBuffer::MockRecoveryNotification();
    ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>* recoveryNotification1 =
        new ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>();

    recoveryNotification1->push_back(PHMFlatBuffer::s_MockRecoveryNotification_p);
    recoveryNotification1->push_back(PHMFlatBuffer::s_MockRecoveryNotification_p);
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmRecoveryNotification())
        .WillRepeatedly(Return(recoveryNotification1));

    ara::core::String* nameRecoveryCfg1Test1 = new ara::core::String("RecoveryNotification_1");
    ara::core::String* nameRecoveryCfg2Test1 = new ara::core::String("RecoveryNotification_2");

    // Simulate context keys for instance specifier search
    EXPECT_CALL(*PHMFlatBuffer::s_MockRecoveryNotification_p, shortName())
        .Times(2)
        .WillOnce(Return(nameRecoveryCfg1Test1))
        .WillOnce(Return(nameRecoveryCfg2Test1));

    // Instance specifiers
    ara::core::String* instanceSpecifier1Test1 =
        new ara::core::String("/stm_fake_process/stm_fake_rootSwCompProto/pp_RecoveryHandler1");
    ara::core::String* instanceSpecifier2Test1 =
        new ara::core::String("/stm_fake_process/stm_fake_rootSwCompProto/pp_RecoveryHandler2");
    EXPECT_CALL(*PHMFlatBuffer::s_MockRecoveryNotification_p, instanceSpecifier())
        .Times(2)
        .WillOnce(Return(instanceSpecifier1Test1))
        .WillOnce(Return(instanceSpecifier2Test1));

    // Configuration for recovery notification
    ara::core::String* functionGroup1Test1 =
        new ara::core::String("/phmTestSystem/phmTest_functionGroupSet/MachineFG1");
    ara::core::String* functionGroup2Test1 =
        new ara::core::String("/phmTestSystem/phmTest_functionGroupSet/MachineFG2");
    EXPECT_CALL(*PHMFlatBuffer::s_MockRecoveryNotification_p, functionGroupMetaModelIdentifier())
        .Times(2)
        .WillOnce(Return(functionGroup1Test1))
        .WillOnce(Return(functionGroup2Test1));
    EXPECT_CALL(*PHMFlatBuffer::s_MockRecoveryNotification_p, recoveryNotificationTimeout())
        .Times(2)
        .WillOnce(Return(450.0))
        .WillOnce(Return(500.0));
    EXPECT_CALL(*PHMFlatBuffer::s_MockRecoveryNotification_p, shouldFireWatchdog())
        .Times(2)
        .WillRepeatedly(Return(false));
    EXPECT_CALL(*timers::s_mockTimeConversion_p, convertMilliSecToNanoSec(_))
        .Times(2)
        .WillOnce(Return(450000000))
        .WillOnce(Return(500000000));

    // Link global supervision with recovery notification
    EXPECT_CALL(*PHMFlatBuffer::s_MockRecoveryNotification_p, refGlobalSupervisionIndex())
        .Times(2)
        .WillOnce(Return(0))
        .WillOnce(Return(1));
    EXPECT_CALL(*supervision::s_mockGlobal_p, registerRecoveryNotification(_)).Times(2);

    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName())
        .Times(2)
        .WillOnce(Return("GlobalSupervision_1"))
        .WillOnce(Return("GlobalSupervision_2"));

    EXPECT_EQ(phmFlatCfgFactory->createRecoveryNotifications(notifications, globals), true);
    EXPECT_EQ(notifications.size(), 2);
    notifications.clear();

    // TEST 2: Positive Test - Recovery notification is not configured (PhmRecoveryNotification() returns nullptr)
    // RecoveryNotification PPortPrototyping
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmRecoveryNotification()).WillRepeatedly(Return(nullptr));

    EXPECT_EQ(phmFlatCfgFactory->createRecoveryNotifications(notifications, globals), true);
    EXPECT_EQ(notifications.size(), 0);
    notifications.clear();
    delete PHMFlatBuffer::s_MockRecoveryNotification_p;

    // TEST 3: Positive Test - Recovery notification is not configured (PhmRecoveryNotification() returns empty list)
    // RecoveryNotification PPortPrototyping
    const ara::core::Vector<PHMFlatBuffer::RecoveryNotification*> emptyRecovery{};
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmRecoveryNotification()).WillRepeatedly(Return(&emptyRecovery));
    EXPECT_EQ(phmFlatCfgFactory->createRecoveryNotifications(notifications, globals), true);
    EXPECT_EQ(notifications.size(), 0);
    notifications.clear();

    // TEST 4: Negative Test - Exception due to failure in memory allocation for Recovery Notification
    // RecoveryNotification PPortPrototyping
    PHMFlatBuffer::s_MockRecoveryNotification_p = new PHMFlatBuffer::MockRecoveryNotification();
    ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>* recoveryNotification3 =
        new ara::core::Vector<PHMFlatBuffer::RecoveryNotification*>();

    recoveryNotification3->push_back(PHMFlatBuffer::s_MockRecoveryNotification_p);
    recoveryNotification3->push_back(PHMFlatBuffer::s_MockRecoveryNotification_p);
    recoveryNotification3->push_back(PHMFlatBuffer::s_MockRecoveryNotification_p);
    recoveryNotification3->push_back(PHMFlatBuffer::s_MockRecoveryNotification_p);

    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmRecoveryNotification())
        .WillRepeatedly(Return(recoveryNotification3));

    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(recovery::Notification) * 4;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0;
    s_mockNewfailNewOperation = true;

    logCheck.capture();
    EXPECT_EQ(phmFlatCfgFactory->createRecoveryNotifications(notifications, globals), false);
    logCheck.expectLog(__LINE__, {"ERROR", "Could not create all necessary recovery notifications", "std::bad_alloc"},
                       true /*permissive*/);
    s_mockNewfailNewOperation = false;
    EXPECT_EQ(notifications.size(), 0);
    notifications.clear();

    delete recoveryNotification1;
    delete recoveryNotification3;
    delete nameRecoveryCfg1Test1;
    delete nameRecoveryCfg2Test1;
    delete instanceSpecifier1Test1;
    delete instanceSpecifier2Test1;
    delete functionGroup1Test1;
    delete functionGroup2Test1;

    delete PHMFlatBuffer::s_MockRecoveryNotification_p;
}

namespace
{
/// @brief Assemble list of Global Supervision instances
/// @param[in] count  Number of instances to include in the vector
/// @return Vector of Global supervisions
ara::core::Vector<supervision::Global> createGlobalSupervisions(std::size_t count)
{
    ara::core::Vector<supervision::Global> globals;
    ara::core::Vector<int16_t> refFunctionGroupStatesIds;
    ara::core::Vector<timers::NanoSecondType> tolerances;
    for (std::size_t i = 0; i < count; i++)
    {
        globals.emplace_back(supervision::GlobalSupervisionCfg{refFunctionGroupStatesIds, tolerances});
    }
    return globals;
}

/// @brief Assemble list of PHMFlatBuffer::s_MockRecoveryNotification_p
/// @param[in] count  Number of instances to include in the vector
/// @return Vector of PHMFlatBuffer::s_MockRecoveryNotification_p
ara::core::Vector<PHMFlatBuffer::RecoveryNotification*> createRecoveryNotifications(const std::size_t count)
{
    PHMFlatBuffer::s_MockRecoveryNotification_p = new PHMFlatBuffer::MockRecoveryNotification();
    ara::core::Vector<PHMFlatBuffer::RecoveryNotification*> notifications;
    for (std::size_t i = 0; i < count; i++)
    {
        notifications.push_back(PHMFlatBuffer::s_MockRecoveryNotification_p);
    }
    return notifications;
}
}  // namespace

/// @page FlatCfgFactoryUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify creation of dummy recovery notification objects**
///
/// _`VerifyCreateRecoveryNotificationsForWatchdogFiring`
///
/// ========= ============================================================== ==============================
/// Test Step Description                                                    Expectation
/// ========= ============================================================== ==============================
///   Setup   PHMFlatCfgFactory is initialized
///           A PHMFlatBuffer::RecoveryNotification with
///           shouldFireWatchdog=true is configured
///     1     createRecoveryNotifications() is invoked                        Successfully created
///                                                                           1 Dummy RecoveryNotification
/// ========= ============================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(FlatCfgFactory_UT, VerifyCreateRecoveryNotificationsForWatchdogFiring)
{

    // Setup
    auto phmFlatCfgFactory = createInitializedFactory();
    //  Global Supervisions
    ara::core::Vector<supervision::Global> globals = createGlobalSupervisions(1);
    //  RecoveryNotifications
    ara::core::Vector<PHMFlatBuffer::RecoveryNotification*> recoveryNotification1 = createRecoveryNotifications(1);
    EXPECT_CALL(*PHMFlatBuffer::s_mockPHMEcuCfg_p, PhmRecoveryNotification())
        .WillRepeatedly(Return(&recoveryNotification1));

    //  Link global supervision with recovery notification
    EXPECT_CALL(*PHMFlatBuffer::s_MockRecoveryNotification_p, refGlobalSupervisionIndex()).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*PHMFlatBuffer::s_MockRecoveryNotification_p, shouldFireWatchdog()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*supervision::s_mockGlobal_p, registerRecoveryNotification(_)).Times(1);
    EXPECT_CALL(*supervision::s_mockISupervision_p, getConfigName()).Times(1).WillOnce(Return("GlobalSupervision_1"));

    // Step 1
    ara::core::Vector<recovery::Notification> notifications;
    ASSERT_THAT(phmFlatCfgFactory->createRecoveryNotifications(notifications, globals), Eq(true));
    ASSERT_THAT(notifications, SizeIs(1));
    ASSERT_THAT(notifications[0].getConfigName(), Eq(""));  // dummy recovery notifications have empty names

    delete PHMFlatBuffer::s_MockRecoveryNotification_p;
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    PHMFlatBuffer::s_mockValidPhmEcuCfg_p = new PHMFlatBuffer::PHMEcuCfg();

    int testResult = RUN_ALL_TESTS();

    delete PHMFlatBuffer::s_mockProcess_p;
    delete ifappl::s_mockSupervisedEntityIfDaemon_p;
    delete[] ifappl::s_mockCheckpointObserverArray_p;
    delete supervision::s_mockISupervision_p;
    delete PHMFlatBuffer::s_MockPhmLocalSupervision_p;
    delete PHMFlatBuffer::s_MockPhmRefDeadlineSupervision_p;
    delete PHMFlatBuffer::s_MockPhmRefLogicalSupervision_p;
    delete PHMFlatBuffer::s_MockPhmRefAliveSupervision_p;
    delete supervision::s_mockAlive_p;
    delete supervision::s_mockLocal_p;
    delete supervision::s_mockLogical_p;
    delete supervision::s_mockGraphElement_p;
    delete supervision::s_mockGlobal_p;
    delete ifexm::s_mockProcessState_p;
    delete ifexm::s_mockProcessStateReader_p;
    delete recovery::s_mockNotification_p;
    delete timers::s_mockTimeConversion_p;
    delete exm::psc::s_mockProcessDataBaseClient_p;
    delete PHMFlatBuffer::s_mockValidPhmEcuCfg_p;
    delete PHMFlatBuffer::s_mockPHMEcuCfg_p;

    return testResult;
}

//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <cstring>

#include "MockCheckpointObserver.hpp"
#include "MockISupervision.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "bosch/vrte/saf/ipc/IpcServer.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

// Required to cover unreachable default switch-case
#define private public
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"

using namespace bosch::vrte::saf;
using namespace bosch::vrte::saf::ifappl;
using namespace bosch::vrte::saf::timers;
using namespace bosch::vrte::saf::logging;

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

namespace tests
{
namespace unittests
{
// clang-format off
/// @brief Unit Test of SupervisedEntityIfDaemon class
///
/// @page SupervisedEntityIfDaemonUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SupervisedEntityIfDaemon_UT
///      :id: TS_UT_SUPERVISED-ENTITY-IF-DAEMON
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IFAPPL,
///              DD_ERROR_READING_IPC
///      :tags:
///         no_test_req_based,
///         test_interface,
///         test_fault_inj,
///         test_equi_class,
///         test_boundary
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of SupervisedEntityIfDaemon class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for SupervisedEntityIfDaemon class.
///
///      **Test Method Rationales**
///
///        +------------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | Function                     | Test Method     | Equivalence classes / boundaries    | Test case reference                                            |
///        +------------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | SupervisedEntityIfDaemon(    | Interface,      | | - Successful construction         | | - `VerifySeIfDaemonConstruction`_                            |
///        | f_ipcServer_r,               | Equivalence,    | | - (Re-)Throws exception when      | | - `VerifyDaemonConstructorRethrowsExceptions`_               |
///        | f_interfaceName_p)           | Fault Inj.      | |   memory fails                    | |                                                              |
///        +------------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | SupervisedEntityIfDaemon(&&) | Interface       | | - Default move constructor        | | - `SupervisedEntityIfDaemonMoveConstructor`_                 |
///        +------------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | ~SupervisedEntityIfDaemon()  | Interface       | | - Default destructor              | | / (Every test case is exercising the destructor)             |
///        |                              |                 | |   (no observable behavior)        | |                                                              |
///        +------------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | const ara::core::String&     | Interface       | | - Returns value set during        | | - `VerifySeIfDaemonConstruction`_                            |
///        | getInterfaceName()           |                 | |   construction                    | |                                                              |
///        +------------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | attachCheckpoint             | Interface,      | | - Successful attachment           | | - `VerifyPushOfDataToCheckpointObservers`_                   |
///        | (f_checkpoint_r)             | Equivalence,    | | - Attachment fails due to         | | - `VerifyAttachCheckpointThrowsExceptions`_                  |
///        |                              | Fault Inj.      | |   insufficient memory             | |                                                              |
///        |                              |                 | |   (throws exception)              | |                                                              |
///        +------------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | updateData(f_observable_r)   | Interface,      | | - Process started,                | | - `VerifyCheckForNewData_WithActivateRequest`_               |
///        |                              | Equivalence     | |   state=[init,running]            | |                                                              |
///        |                              |                 | | - Process terminated, state=[off] | | - `VerifyCheckForNewData_WithActivateRequest`_               |
///        |                              |                 | | - Ignored states                  | |                                                              |
///        |                              |                 | |   [idle,starting,sigterm]         | | - `VerifyCheckForNewData_WithoutActivateRequest`_ ,          |
///        |                              |                 | |                                   | |   `SigtermStateDoesNotDeactivateTheInterface`_               |
///        +------------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | checkForNewData              | Interface,      | | - receive 0 checkpoints           | | - `VerifyCheckForNewData_WithoutActivateRequest`_            |
///        | (f_syncTimestamp)            | Equivalence,    | | - receive >=1 checkpoints         | | - `VerifyCheckForNewData_WithActivateRequest`_               |
///        |                              | Boundary        | | - syncTimestamp: [0..UINT64_MAX]  | |                                                              |
///        |                              |                 | |   - min syncTimestamp:0           | | - `VerifyCheckForNewData_WithActivateRequest`_               |
///        |                              |                 | |   - max syncTimestamp:UINT64_MAX  | | - `VerifyCheckForNewData_WithActivateRequest`_               |
///        |                              |                 | |                                   | |                                                              |
///        |                              |                 | | For further cases see             | |                                                              |
///        |                              |                 | | state transition table below      | |                                                              |
///        +------------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///
///        The internal behavior of SupervisedEntityIfDaemon::checkForNewData() method can be described as a state machine, see also :ref:`Read Supervised Entity Interface<seq-read-supervised-entity-interface>`:
///
///        +------------------------------+-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        |  State                       | Input           | Action                              | Next State    | Test Case                                          |
///        +------------------------------+-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        | Inactive                     | /               | /                                   | Inactive      | `VerifyCheckForNewData_WithoutActivateRequest`_    |
///        +                              +-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        |                              | Process         | Do actions in Active state          | Active        | `VerifyCheckForNewData_WithActivateRequest`_       |
///        |                              | activated       |                                     |               |                                                    |
///        +------------------------------+-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        | Active                       | /               | Read and push checkpoints until     | Active        | `VerifyPushOfDataToCheckpointObservers`_           |
///        |                              |                 | syncTimestamp                       |               |                                                    |
///        +                              +-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        |                              | Last process    | Read and push checkpoints until     | Active        | `VerifyCheckForNewData_WithActivateRequest`_       |
///        |                              | state is active | syncTimestamp                       |               |                                                    |
///        +                              +-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        |                              | Last process    | Read and push checkpoints until     | Inactive      | `VerifyCheckForNewData_WithActivateRequest`_       |
///        |                              | state is        | syncTimestamp                       |               |                                                    |
///        |                              | inactive        |                                     |               |                                                    |
///        +                              +-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        |                              | Ipc             | Push overflow to observers          | Overflow      | `VerifyBufferOverflowCheck`_                       |
///        |                              | overflow        |                                     |               |                                                    |
///        +                              +-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        |                              | Error when      | Push successfully read checkpoints  | Overflow      | `VerifyErrorReaction_ErrorReadingFromIpc`_         |
///        |                              | reading from    | to observers, then push overflow    |               | `VerifyErrorReaction_ErrorRemovingElementFromIpc`_ |
///        |                              | ipc             | to observers.                       |               |                                                    |
///        +------------------------------+-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        | Overflow                     | /               | /                                   | Overflow      | `VerifyBufferOverflowCheck`_                       |
///        +                              +-----------------+-------------------------------------+---------------+----------------------------------------------------+
///        |                              | Process         | Push overflow again to observers    | Overflow      | `VerifyCheckForNewData_WithActivateRequest`_       |
///        |                              | restarted       |                                     |               |                                                    |
///        +------------------------------+-----------------+-------------------------------------+---------------+----------------------------------------------------+
///
///        As there are no dedicated requirements for reading data from shared memory, requirements based testing
///        method is not applicable.
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisedEntityIfDaemonUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

using test::LogCheck;

class SupervisedEntityIfDaemon_UT : public ::testing::Test
{
protected:
    SupervisedEntityIfDaemon_UT()
    {
    }
    void SetUp() override
    {
        resetCommonConfig();
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessState_p));
        // s_mockCheckpointObserverArray_p is unused
    }
    ~SupervisedEntityIfDaemon_UT()
    {
    }

    void resetCommonConfig(void)
    {
        someSupervisedEntityIf_p = std::make_unique<SupervisedEntityIfDaemon>(ipcServer, "InterfaceName");
    }

    CheckpointIpcServer ipcServer;
    std::unique_ptr<SupervisedEntityIfDaemon> someSupervisedEntityIf_p;

    LogCheck logCheck;
};

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of the SupervisedEntityIfDaemon class**
///
/// _`VerifySeIfDaemonConstruction`
///
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// |Test Step |        Description                                           |    Expected Result                     |
/// +==========+==============================================================+========================================+
/// |  1       |Create an object of SupervisedEntityIfDaemon class by passing |                                        |
/// |          |the reference of the default data                             |                                        |
/// |          |                                                              |                                        |
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// |  2       |Verify if interface name is stored correctly                  |getInterfaceName() returns              |
/// |          |                                                              |the interface name that was passed to   |
/// |          |                                                              |the constructor                         |
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifySeIfDaemonConstruction)
{
    ifappl::CheckpointIpcServer ipcServer;
    someSupervisedEntityIf_p = std::make_unique<SupervisedEntityIfDaemon>(ipcServer, "InterfaceName");

    ASSERT_THAT(someSupervisedEntityIf_p->getInterfaceName(), ::testing::Eq("InterfaceName"));
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the constructor throws any exceptions to the user**
///
/// _`VerifyDaemonConstructorRethrowsExceptions`
///
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// |Test Step |        Description                                           |    Expected Result                     |
/// +==========+==============================================================+========================================+
/// |  1       |Check whether the SupervisedEntityIfDaemon is noexcept        | Constructor is *not* noexcept          |
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyDaemonConstructorRethrowsExceptions)
{
    EXPECT_FALSE(
        (std::is_nothrow_constructible<SupervisedEntityIfDaemon, ifappl::CheckpointIpcServer&, const char*>::value));
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify ring buffer overflow detection mechanism**
///
/// _`VerifyBufferOverflowCheck`
///
/// +----------+-------------------------------------------+----------------------+
/// |Test Step |        Description                        |    Expected Result   |
/// +==========+===========================================+======================+
/// |  Setup   |Create SupervisedEntityIfDaemon            |                      |
/// +----------+-------------------------------------------+----------------------+
/// |  1       |Send process state init                    |                      |
/// +----------+-------------------------------------------+----------------------+
/// |  2       |Make Ipc server return overflow status     | Data loss detected   |
/// |          |when invoking checkForNewData()            |                      |
/// +----------+-------------------------------------------+----------------------+
/// |  3       |Invoke checkForNewData() again             | IPC methods are not  |
/// |          |                                           | called (interface    |
/// |          |                                           | continues to be in   |
/// |          |                                           | overflow state)      |
/// +----------+-------------------------------------------+----------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyBufferOverflowCheck)
{
    // 1
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 2
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(true));

    logCheck.capture();
    someSupervisedEntityIf_p->checkForNewData(1000);
    logCheck.expectLog(__LINE__, {LogCheck::WARNING, "data loss", "occurred"});

    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).Times(0);
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _)).Times(0);
    someSupervisedEntityIf_p->checkForNewData(1000);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the push of the checkpoint report information (ID and timestamp) to the checkpoint observer
/// classes**
///
/// _`VerifyPushOfDataToCheckpointObservers`
///
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |Test Step |        Description                                                |    Expected Result            |
/// +==========+===================================================================+===============================+
/// |  Setup   |Create SupervisedEntityIfDaemon                                    |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  1       |Send process state init                                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  2       |Store a few checkpoint information (ID, timestamp) into the buffer |                               |
/// |          |Ringbuffer element 0: 15 ID, 10ms                                  |                               |
/// |          |Ringbuffer element 1: 16 ID, 20ms                                  |                               |
/// |          |Ringbuffer element 2: 15 ID, 31ms                                  |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  3       |Call check for new data with sync timestamp 30ms                   | 2 checkpoints are pushed      |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  4       |Call check for new data with sync timestamp 60ms                   | 1 checkpoints are pushed      |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  5       |Call check for new data with sync timestamp 90ms                   | 0 checkpoints are pushed      |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyPushOfDataToCheckpointObservers)
{
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 1
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 2
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .Times(3)
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 10 * 1000 * 1000;
                checkpointId = 15U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 20 * 1000 * 1000;
                checkpointId = 16U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 31 * 1000 * 1000;
                checkpointId = 15U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }));
    EXPECT_CALL(*CheckpointIpcServer::mock, pop()).Times(2).WillRepeatedly(Return(true));

    // 3
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(4)
        .WillOnce(Return(15U))   // CheckpointId 15   1st loop
        .WillOnce(Return(16U))   // CheckpointId 16
        .WillOnce(Return(15U))   // CheckpointId 15   2nd loop
        .WillOnce(Return(16U));  // CheckpointId 16
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(10 * 1000 * 1000));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(20 * 1000 * 1000));
    someSupervisedEntityIf_p->checkForNewData(30 * 1000 * 1000);

    // 4
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .Times(2)
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 31 * 1000 * 1000;
                checkpointId = 15U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(Return(CheckpointIpcServer::EIpcPeekResult::kNoDataToRead));
    EXPECT_CALL(*CheckpointIpcServer::mock, pop()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(2)
        .WillOnce(Return(15U))   // CheckpointId 15
        .WillOnce(Return(16U));  // CheckpointId 16
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(31 * 1000 * 1000));
    someSupervisedEntityIf_p->checkForNewData(60 * 1000 * 1000);

    // 5
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .WillOnce(Return(CheckpointIpcServer::EIpcPeekResult::kNoDataToRead));
    someSupervisedEntityIf_p->checkForNewData(90 * 1000 * 1000);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that attachCheckpoint function is *not* marked noexcept so that it
/// forwards any exceptions thrown by dependent classes**
///
/// _`VerifyAttachCheckpointThrowsExceptions`
///
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |Test Step |        Description                                                |    Expected Result            |
/// +==========+===================================================================+===============================+
/// |  Setup   |Create SupervisedEntityIfDaemon                                    |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  1       |Check the exception specifier of attachCheckpoint method           | Method is *not* noexcept      |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyAttachCheckpointThrowsExceptions)
{
    EXPECT_FALSE(noexcept(someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p)));
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that internal state of SupervisedEntityIfDaemon is correctly moved to the new object when
/// using the move constructor**
///
/// _`SupervisedEntityIfDaemonMoveConstructor`
///
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |Test Step |        Description                                                |    Expected Result            |
/// +==========+===================================================================+===============================+
/// |  Setup   |Create SupervisedEntityIfDaemon daemon1 and register a checkpoint  |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  1       |Send process state init to daemon1                                 | daemon1 can now read          |
/// |          |                                                                   | checkpoints                   |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  2       |Move construct SupervisedEntityIfDaemon daemon2                    | daemon2 returns the same      |
/// |          |from daemon1                                                       | interfaceName as daemon1      |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  3       |Invoke checkForNewData on daemon2 and read one reported checkpoint | The checkpoint observer       |
/// |          |                                                                   | originally registered for     |
/// |          |                                                                   | daemon1 is notified           |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, SupervisedEntityIfDaemonMoveConstructor)
{
    SupervisedEntityIfDaemon daemon1(ipcServer, "InterfaceName");
    daemon1.attachCheckpoint(*s_mockCheckpointObserver_p);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    daemon1.updateData(*ifexm::s_mockProcessState_p);

    SupervisedEntityIfDaemon daemon2(std::move(daemon1));
    ASSERT_THAT(daemon2.getInterfaceName(), ::testing::Eq("InterfaceName"));

    // Read one checkpoint from move constructed interface to verify that original observers
    // were correctly moved
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .Times(2)
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 123456;
                checkpointId = 15U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(Return(CheckpointIpcServer::EIpcPeekResult::kNoDataToRead));
    EXPECT_CALL(*CheckpointIpcServer::mock, pop()).WillOnce(Return(true));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId()).WillOnce(Return(15U));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(123456));
    daemon2.checkForNewData(UINT64_MAX);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the reported checkpoint ID and the timestamp**
///
/// _`VerifyGetCheckpointIDTimestamp`
///
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |Test Step |        Description                                                |    Expected Result              |
/// +==========+===================================================================+=================================+
/// |  Setup   |Create SupervisedEntityIfDaemon                                    |                                 |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  1       |Send process state init                                            |                                 |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  2       |Store a few checkpoint information (ID, timestamp) into the buffer |                                 |
/// |          | - ID: 15, timestamp: 0x12345678                                   |                                 |
/// |          | - ID: 16, timestamp: 0x12345679                                   |                                 |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  3       |Invoke checkForNewData(UINT64_MAX) and verify the data pushed to   |getCheckpointId(0) = 15U         |
/// |          |observers. Read the ID and timestamp of the reported checkpoint    |getCheckpointTimestamp(0) =      |
/// |          |using the method getCheckpointId(), getCheckpointTimestamp()       |0x12345678                       |
/// |          |                                                                   |getCheckpointId(1) = 16U         |
/// |          |                                                                   |getCheckpointTimestamp(1) =      |
/// |          |                                                                   |0x12345679                       |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyGetCheckpointIDTimestamp)
{
    // 1
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 2
    // Checkpoints with IDs 15, 16 was reported from the application, with dummy timestamps
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .Times(3)
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 0x12345678;
                checkpointId = 15U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 0x12345679;
                checkpointId = 16U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(Return(CheckpointIpcServer::EIpcPeekResult::kNoDataToRead));
    EXPECT_CALL(*CheckpointIpcServer::mock, pop()).Times(2).WillRepeatedly(Return(true));

    // 3
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(4)
        .WillOnce(Return(15U))   // CheckpointId 15   1st loop
        .WillOnce(Return(16U))   // CheckpointId 16
        .WillOnce(Return(15U))   // CheckpointId 15   2nd loop
        .WillOnce(Return(16U));  // CheckpointId 16
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0x12345678));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0x12345679));
    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the reading of new checkpoint data for activate interface**
///
/// _`VerifyCheckForNewData_WithActivateRequest`
///
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |Test Step |        Description                                                |    Expected Result            |
/// +==========+===================================================================+===============================+
/// |  Setup   |Create SupervisedEntityIfDaemon and attach 2 checkpoints           |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  1       |Send the following process updates to the Interface                |                               |
/// |          |  - Status: init                                                   |                               |
/// |          |  - Status: running                                                |                               |
/// |          |  - Status: sigterm                                                |                               |
/// |          |  - Status: off                                                    |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  2       |Simulate RingBuffer Overflow                                       |2 Checkpoints are informed for |
/// |          |Call checkForNewData with max timestamp                            |Data loss event.               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  3       |Send the following process updates to the Interface                |                               |
/// |          |  - Status: init (try to activate)                                 |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  4       |Call checkForNewData with max timestamp and data loss event        |0 Checkpoints receive Data.    |
/// |          |is pushed again to observers after the process restart.            |2 Checkpoints receive data     |
/// |          |                                                                   |loss event                     |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  5       |Create SupervisedEntityIfDaemon and attach 2 checkpoints           |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  6       |Send the following process updates to the Interface                |                               |
/// |          |  - Status: init                                                   |                               |
/// |          |  - Status: running                                                |                               |
/// |          |  - Status: sigterm                                                |                               |
/// |          |  - Status: off                                                    |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  7       |Store a two checkpoint information (ID, timestamp) into the buffer |                               |
/// |          |Ringbuffer element 0: 15 ID, 0ns                                   |                               |
/// |          |Ringbuffer element 1: 16 ID, 1ns                                   |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  8       |Call checkForNewData with min timestamp 0                          |1 Checkpoint receives Data     |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  9       |Create SupervisedEntityIfDaemon and attach 2 checkpoints           |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 10       |Send the following process updates to the Interface                |                               |
/// |          |  - Status: init                                                   |                               |
/// |          |  - Status: running                                                |                               |
/// |          |  - Status: sigterm                                                |                               |
/// |          |  - Status: off                                                    |                               |
/// |          |  - Status: init                                                   |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 11       |Call checkForNewData with max timestamp                            |0 Checkpoints receive Data     |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 12       |Store a two checkpoint information (ID, timestamp) into the buffer |                               |
/// |          |Ringbuffer element 0: 15 ID, UINT64_MAX-1                          |                               |
/// |          |Ringbuffer element 1: 16 ID, UINT64_MAX                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 13       |Call checkForNewData with max timestamp UINT64_MAX                 |2 Checkpoints receive Data     |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyCheckForNewData_WithActivateRequest)
{
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 1
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(4)
        .WillOnce(Return(ifexm::ProcessState::EProcState::init))
        .WillOnce(Return(ifexm::ProcessState::EProcState::running))
        .WillOnce(Return(ifexm::ProcessState::EProcState::sigterm))
        .WillOnce(Return(ifexm::ProcessState::EProcState::off));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 2
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(true));

    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, setDataLossEvent(true)).Times(2);
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0)).Times(2);

    logCheck.capture();
    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);
    logCheck.expectLog(__LINE__, {LogCheck::WARNING, "data loss", "occurred"});

    // 3
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(1)
        .WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 4
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, setDataLossEvent(true)).Times(2);
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0)).Times(2);

    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);

    // 5
    resetCommonConfig();
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 6
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(4)
        .WillOnce(Return(ifexm::ProcessState::EProcState::init))
        .WillOnce(Return(ifexm::ProcessState::EProcState::running))
        .WillOnce(Return(ifexm::ProcessState::EProcState::sigterm))
        .WillOnce(Return(ifexm::ProcessState::EProcState::off));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 7
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .Times(2)
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 0;
                checkpointId = 15U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 1;
                checkpointId = 16U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }));
    EXPECT_CALL(*CheckpointIpcServer::mock, pop()).Times(1).WillRepeatedly(Return(true));

    // 8
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(2)
        .WillOnce(Return(15U))   // CheckpointId 15
        .WillOnce(Return(16U));  // CheckpointId 16
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0));

    someSupervisedEntityIf_p->checkForNewData(0);

    // 9
    resetCommonConfig();
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 10
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(5)
        .WillOnce(Return(ifexm::ProcessState::EProcState::init))
        .WillOnce(Return(ifexm::ProcessState::EProcState::running))
        .WillOnce(Return(ifexm::ProcessState::EProcState::sigterm))
        .WillOnce(Return(ifexm::ProcessState::EProcState::off))
        .WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 11
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .WillOnce(Return(CheckpointIpcServer::EIpcPeekResult::kNoDataToRead));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(_)).Times(0);
    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);

    // 12
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .Times(3)
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = UINT64_MAX - 1;
                checkpointId = 15U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = UINT64_MAX;
                checkpointId = 16U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(Return(CheckpointIpcServer::EIpcPeekResult::kNoDataToRead));
    EXPECT_CALL(*CheckpointIpcServer::mock, pop()).WillRepeatedly(Return(true));

    // 13
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(4)
        .WillOnce(Return(15U))   // CheckpointId 15   1st loop
        .WillOnce(Return(16U))   // CheckpointId 16
        .WillOnce(Return(15U))   // CheckpointId 15   2nd loop
        .WillOnce(Return(16U));  // CheckpointId 16
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(UINT64_MAX - 1));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(UINT64_MAX));

    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the reading of new checkpoint data for inactive interface**
///
/// _`VerifyCheckForNewData_WithoutActivateRequest`
///
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |Test Step |        Description                                                |    Expected Result              |
/// +==========+===================================================================+=================================+
/// |  Setup   |Create SupervisedEntityIfDaemon                                    |                                 |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  1       |Report process states idle, starting                               | States will be ignored and do   |
/// |          |                                                                   | not activate the interface      |
/// |          |                                                                   | (IPC APIs not called in step 2) |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  2       |Call checkForNewData with max timestamp                            | API for reading data from IPC   |
/// |          |                                                                   | (peek) is not called            |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyCheckForNewData_WithoutActivateRequest)
{
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .WillOnce(Return(ifexm::ProcessState::EProcState::idle))
        .WillOnce(Return(ifexm::ProcessState::EProcState::starting));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _)).Times(0);

    // 2
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, setDataLossEvent(_)).Times(0);
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(_)).Times(0);
    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that receiving sigterm process state does not deactivate the interface**
///
/// _`SigtermStateDoesNotDeactivateTheInterface`
///
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |Test Step |        Description                                                |    Expected Result              |
/// +==========+===================================================================+=================================+
/// |  Setup   |Create SupervisedEntityIfDaemon                                    |                                 |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  1       |Activate the interface by sending init process state.              | IPC APIs are called             |
/// |          |Invoke checkForNewData() method.                                   | to read checkpoints.            |
/// |          |                                                                   | (Interface is active)           |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  2       |Send sigterm process state.                                        | IPC APIs are called             |
/// |          |Invoke checkForNewData() method.                                   | to read checkpoints.            |
/// |          |                                                                   | (Interface is still active)     |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, SigtermStateDoesNotDeactivateTheInterface)
{
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillRepeatedly(Return(false));

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .WillOnce(Return(CheckpointIpcServer::EIpcPeekResult::kNoDataToRead));
    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::sigterm));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .WillOnce(Return(CheckpointIpcServer::EIpcPeekResult::kNoDataToRead));
    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the error reaction in response to an ipc error**
///
/// _`VerifyErrorReaction_ErrorReadingFromIpc`
///
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |Test Step |        Description                                                |    Expected Result            |
/// +==========+===================================================================+===============================+
/// |  Setup   |Create SupervisedEntityIfDaemon                                    |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  1       |Send process state init                                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  2       | Make Ipc connection                                               |                               |
/// |          |   * read 1 checkpoint successfully                                |                               |
/// |          |   * return IpcError code for further reading                      |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  3       |Call check for new data with sync timestamp 30ms                   |  1 Checkpoint is pushed to    |
/// |          |                                                                   |  observers                    |
/// |          |                                                                   |  Data loss sent to Observers  |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyErrorReaction_ErrorReadingFromIpc)
{
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 1
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 2
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .Times(2)
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 10 * 1000 * 1000;
                checkpointId = 15U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }))
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 0;
                checkpointId = 0;
                return CheckpointIpcServer::EIpcPeekResult::kIpcError;
            }));
    EXPECT_CALL(*CheckpointIpcServer::mock, pop()).Times(1).WillOnce(Return(true));

    // 3
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(2)
        .WillOnce(Return(15U))   // CheckpointId 15   1st loop
        .WillOnce(Return(16U));  // CheckpointId 16
    // Push correctly read checkpoint
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(10 * 1000 * 1000));
    // Push data loss events
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, setDataLossEvent(true)).Times(2);
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0)).Times(2);
    someSupervisedEntityIf_p->checkForNewData(30 * 1000 * 1000);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the error reaction in response failing to remove an element from Ipc channel**
///
/// _`VerifyErrorReaction_ErrorRemovingElementFromIpc`
///
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |Test Step |        Description                                                |    Expected Result            |
/// +==========+===================================================================+===============================+
/// |  Setup   |Create SupervisedEntityIfDaemon                                    |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  1       |Send process state init                                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  2       | Make Ipc connection                                               |                               |
/// |          |   * read 1 checkpoint successfully                                |                               |
/// |          |   * return an error when removing the read element from ipc       |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  3       |Call check for new data with sync timestamp 30ms                   |  1 Checkpoint is pushed to    |
/// |          |                                                                   |  observers                    |
/// |          |                                                                   |  Data loss sent to Observers  |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyErrorReaction_ErrorRemovingElementFromIpc)
{
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 1
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 2
    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).WillOnce(Return(false));
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _))
        .Times(1)
        .WillOnce(::testing::Invoke(
            [](auto& timestamp, auto& checkpointId)
            {
                timestamp = 10 * 1000 * 1000;
                checkpointId = 15U;
                return CheckpointIpcServer::EIpcPeekResult::kOk;
            }));
    EXPECT_CALL(*CheckpointIpcServer::mock, pop()).WillOnce(Return(false));

    // 3
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(2)
        .WillOnce(Return(15U))   // CheckpointId 15   1st loop
        .WillOnce(Return(16U));  // CheckpointId 16
    // Push correctly read checkpoint
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(10 * 1000 * 1000));
    // Push data loss events
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, setDataLossEvent(true)).Times(2);
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0)).Times(2);
    someSupervisedEntityIf_p->checkForNewData(30 * 1000 * 1000);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: In case the internal state value is not a valid enum value, none of the defined state transitions
/// are used.**
///
/// _`CorruptedInternalState`
///
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |Test Step |        Description                                                |    Expected Result            |
/// +==========+===================================================================+===============================+
/// |  Setup   |Create SupervisedEntityIfDaemon, register checkpoint and           |                               |
/// |          |send init process state                                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  1       |Set the internal state value to an invalid value                   |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  2       |Invoke checkForNewData()                                           | No external interface is      |
/// |          |                                                                   | invoked                       |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, CorruptedInternalState)
{
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    EXPECT_CALL(*CheckpointIpcServer::mock, hasOverflow()).Times(0);
    EXPECT_CALL(*CheckpointIpcServer::mock, peek(_, _)).Times(0);

    someSupervisedEntityIf_p->status = static_cast<SupervisedEntityIfDaemon::EInternalState>(200);
    someSupervisedEntityIf_p->checkForNewData(1);
}

}  // namespace unittests
}  // namespace tests

// main function of test script
int main(int argc, char** argv)
{
    int retval;

    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    retval = RUN_ALL_TESTS();

    delete ifexm::s_mockProcessState_p;
    delete[] s_mockCheckpointObserverArray_p;

    return retval;
}

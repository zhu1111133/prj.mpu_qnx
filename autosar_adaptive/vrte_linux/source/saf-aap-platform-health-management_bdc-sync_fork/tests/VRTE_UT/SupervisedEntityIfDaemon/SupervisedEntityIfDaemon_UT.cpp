//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <cstring>

#include "MockCheckpointObserver.hpp"
#include "MockISafetyLogger.hpp"
#include "MockISupervision.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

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
/// @brief Unit Test of SupervisedEntityIfDaemon class
///
/// @page SupervisedEntityIfDaemonUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SupervisedEntityIfDaemon_UT
///      :id: TS_CLASS_SUPERVISED-ENTITY-IF-DAEMON
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IFAPPL
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of SupervisedEntityIfDaemon class.
///
///
///      **Test Design**
///
///          Google test with mocked interfaces for SupervisedEntityIfDaemon class.
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisedEntityIfDaemonUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// Provide access to protected elements of class under test

using test::LogCheck;

constexpr uint8_t k_numberOfCheckpointBufferElements{10U};
struct DataExchange
{
    SupervisedEntityHeader defaultData;
    CheckpointBufferElement checkpointRingBuffer[k_numberOfCheckpointBufferElements];
};

class SupervisedEntityIfDaemon_UT : public ::testing::Test
{
protected:
    SupervisedEntityIfDaemon_UT()
    {
    }
    void SetUp()
    {
        resetCommonConfig();
    }
    void TearDown()
    {
    }
    ~SupervisedEntityIfDaemon_UT()
    {
    }

    void resetCommonConfig(void)
    {
        dataExchange_p = std::make_unique<DataExchange>();
        someSupervisedEntityIf_p = std::make_unique<SupervisedEntityIfDaemon>(
            static_cast<SupervisedEntityHeader*>(&(dataExchange_p->defaultData)), "InterfaceName");
        someSupervisedEntityIf_p->setCheckpointBufferSize(k_numberOfCheckpointBufferElements);
    }

    std::unique_ptr<DataExchange> dataExchange_p;
    std::unique_ptr<SupervisedEntityIfDaemon> someSupervisedEntityIf_p;

    LogCheck logCheck;
};

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of the SupervisedEntityIfDaemon class with a test structure for data exchange**
///
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// |Test Step |        Description                                           |    Expected Result                     |
/// +==========+==============================================================+========================================+
/// |  1       |Create an object of SupervisedEntityIfDaemon class by passing |                                        |
/// |          |the reference of the default data                             |                                        |
/// |          |                                                              |                                        |
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// |  2       |Verify if the object of the class is able to write the same   |version values are initialized          |
/// |          |data passed to the constructor during the object creation     |overflow flag = FALSE                   |
/// |          |                                                              |write index = 0U                        |
/// |          |                                                              |global Supervision Status = 0U          |
/// |          |                                                              |interface name = "IntefaceName"         |
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// |  3       |Verify if the tailing elements from the initial read index is |ring buffer size = 100                  |
/// |          |cleared after calling setCheckpointBufferSize()               |checkpointRingBuffer                    |
/// |          |                                                              |[k_numberOfCheckpointBufferElements- 1] |
/// |          |                                                              |checkpointId=0U and timestamp=0U        |
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// |  4       |Verify long interface name                                    |data exchange instance specifier is     |
/// |          |(limit of data exchange is exceeded)                          |equal to the first 500 chars of         |
/// |          |                                                              |interface name                          |
/// |          |                                                              |interface name = "IntefaceName"         |
/// +----------+--------------------------------------------------------------+----------------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyConstruction)
{
    dataExchange_p->defaultData.dataExchangeVersionInfo.majorVersion = 2U;
    dataExchange_p->defaultData.dataExchangeVersionInfo.minorVersion = 0U;
    dataExchange_p->defaultData.dataExchangeVersionInfo.bugfixVersion = 1U;

    dataExchange_p->defaultData.checkpointRingBufferInfo.overflow = true;
    dataExchange_p->defaultData.checkpointRingBufferInfo.writeIndex = 42U;
    dataExchange_p->defaultData.checkpointRingBufferInfo.size = 13U;
    dataExchange_p->defaultData.globalSupervisionStatus = 0xDEADU;
    dataExchange_p->checkpointRingBuffer[k_numberOfCheckpointBufferElements - 1].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[k_numberOfCheckpointBufferElements - 1].timestamp = 0xFFFFFFFFFFFFFFFF;

    someSupervisedEntityIf_p = std::make_unique<SupervisedEntityIfDaemon>(
        static_cast<SupervisedEntityHeader*>(&(dataExchange_p->defaultData)), "InterfaceName");

    // Verify initialization of dataExchange
    EXPECT_EQ(dataExchange_p->defaultData.dataExchangeVersionInfo.majorVersion, k_supEntityDataExchangeMajorVersion);
    EXPECT_EQ(dataExchange_p->defaultData.dataExchangeVersionInfo.minorVersion, k_supEntityDataExchangeMinorVersion);
    EXPECT_EQ(dataExchange_p->defaultData.dataExchangeVersionInfo.bugfixVersion, k_supEntityDataExchangeBugfixVersion);

    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.overflow, false);
    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.writeIndex, 0U);
    EXPECT_EQ(dataExchange_p->defaultData.globalSupervisionStatus, 0U);
    EXPECT_STREQ(dataExchange_p->defaultData.instanceSpecifierPath, "InterfaceName");
    EXPECT_STREQ(someSupervisedEntityIf_p->getInterfaceName().c_str(), "InterfaceName");

    someSupervisedEntityIf_p->setCheckpointBufferSize(k_numberOfCheckpointBufferElements);

    // Verify if the tailing read elements are cleared
    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.size, k_numberOfCheckpointBufferElements);
    EXPECT_EQ(dataExchange_p->checkpointRingBuffer[k_numberOfCheckpointBufferElements - 1].checkpointId, 0U);
    EXPECT_EQ(dataExchange_p->checkpointRingBuffer[k_numberOfCheckpointBufferElements - 1].timestamp, 0U);

    // Verify long interface name
    const char* longInterfaceName_p{
        "Now_we_create_a_interface_name_char_length_that_exceeds___"
        "_the_limit_of_the_default_data_exchange_array_and_see_what_"
        "happens_____________________________________________________"
        "_____________________________________________________________"
        "_____________________________________________________________"
        "_____________________________________________________________"
        "______________yes_this_looks_funny________________________42_"
        "____________________________________________________________now"
        "_we_reached_500|this_is_too_much"};

    const char* expectedLongInterfaceName_p{
        "Now_we_create_a_interface_name_char_length_that_exceeds___"
        "_the_limit_of_the_default_data_exchange_array_and_see_what_"
        "happens____________________________________________________"
        "___________________________________________________________"
        "___________________________________________________________"
        "___________________________________________________________"
        "_____________________yes_this_looks_funny__________________"
        "______42___________________________________________________"
        "__________now_we_reached_500"};

    someSupervisedEntityIf_p = std::make_unique<SupervisedEntityIfDaemon>(
        static_cast<SupervisedEntityHeader*>(&(dataExchange_p->defaultData)), longInterfaceName_p);
    EXPECT_STREQ(dataExchange_p->defaultData.instanceSpecifierPath, expectedLongInterfaceName_p);
    EXPECT_STREQ(someSupervisedEntityIf_p->getInterfaceName().c_str(), longInterfaceName_p);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify ring buffer overflow detection mechanism**
///
/// +----------+-------------------------------------------+----------------------+
/// |Test Step |        Description                        |    Expected Result   |
/// +==========+===========================================+======================+
/// |  Setup   |Create SupervisedEntityIfDaemon            |                      |
/// +----------+-------------------------------------------+----------------------+
/// |  1       |Activate SupervisedEntityIfDaemon          |                      |
/// +----------+-------------------------------------------+----------------------+
/// |  2       |Overwrite the tailing read element (size-1)|Overflow flag = true  |
/// +----------+-------------------------------------------+----------------------+
/// |  3       |Create a second SupervisedEntityIfDaemon   |                      |
/// |          |Activate SupervisedEntityIfDaemon          |                      |
/// |          |Simulate sending of 3 checkpoints          |                      |
/// +----------+-------------------------------------------+----------------------+
/// |  4       |Overwrite the tailing read element (2)     |Overflow flag = true  |
/// +----------+-------------------------------------------+----------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyBufferOverflowCheck)
{
    // 1
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 2
    dataExchange_p->checkpointRingBuffer[k_numberOfCheckpointBufferElements - 1].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[k_numberOfCheckpointBufferElements - 1].timestamp = 0xFFFFFFFFFFFFFFFF;

    logCheck.capture();
    someSupervisedEntityIf_p->checkForNewData(1000);
    logCheck.expectLog(__LINE__, {LogCheck::WARNING, "data loss", "occurred"});

    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.overflow, true);

    // 3
    resetCommonConfig();
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.overflow, false);

    // Simulate new data
    dataExchange_p->checkpointRingBuffer[0].checkpointId = 1;
    dataExchange_p->checkpointRingBuffer[0].timestamp = 1000;
    dataExchange_p->checkpointRingBuffer[1].checkpointId = 1;
    dataExchange_p->checkpointRingBuffer[1].timestamp = 2000;
    dataExchange_p->checkpointRingBuffer[2].checkpointId = 1;
    dataExchange_p->checkpointRingBuffer[2].timestamp = 3000;
    dataExchange_p->defaultData.checkpointRingBufferInfo.writeIndex = 3;

    someSupervisedEntityIf_p->checkForNewData(4000);
    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.overflow, false);
    EXPECT_EQ(dataExchange_p->checkpointRingBuffer[2].checkpointId, 0);
    EXPECT_EQ(dataExchange_p->checkpointRingBuffer[2].timestamp, 0);

    // 4
    dataExchange_p->checkpointRingBuffer[2].checkpointId = 10U;
    dataExchange_p->checkpointRingBuffer[2].timestamp = 1U;

    logCheck.capture();
    someSupervisedEntityIf_p->checkForNewData(8000);
    logCheck.expectLog(__LINE__, {LogCheck::WARNING, "data loss", "occurred"});
    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.overflow, true);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the push of the checkpoint report information (ID and timestamp) to the checkpoint observer
/// classes**
///
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |Test Step |        Description                                                |    Expected Result            |
/// +==========+===================================================================+===============================+
/// |  Setup   |Create SupervisedEntityIfDaemon                                    |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  1       |Activate SupervisedEntityIfDaemon                                  |                               |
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
    dataExchange_p->checkpointRingBuffer[0].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[0].timestamp = 10 * 1000 * 1000;  // 10ms absolute time
    dataExchange_p->checkpointRingBuffer[1].checkpointId = 16U;
    dataExchange_p->checkpointRingBuffer[1].timestamp = 20 * 1000 * 1000;  // 20ms absolute time
    dataExchange_p->checkpointRingBuffer[2].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[2].timestamp = 31 * 1000 * 1000;  // 31ms absolute time
    // Since 2 checkpoints were reported, write index is incremented by 3
    dataExchange_p->defaultData.checkpointRingBufferInfo.writeIndex = 3U;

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
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(2)
        .WillOnce(Return(15U))   // CheckpointId 15
        .WillOnce(Return(16U));  // CheckpointId 16
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(31 * 1000 * 1000));
    someSupervisedEntityIf_p->checkForNewData(60 * 1000 * 1000);

    // 5
    someSupervisedEntityIf_p->checkForNewData(90 * 1000 * 1000);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the reported checkpoint ID and the timestamp**
///
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |Test Step |        Description                                                |    Expected Result              |
/// +==========+===================================================================+=================================+
/// |  Setup   |Create SupervisedEntityIfDaemon                                    |                                 |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  1       |Activate SupervisedEntityIfDaemon                                  |                                 |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  2       |Store a few checkpoint information (ID, timestamp) into the buffer |                                 |
/// |          | - ID: 15, timestamp: 0x12345678                                   |                                 |
/// |          | - ID: 16, timestamp: 0x12345679                                   |                                 |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  3       |Read the ID and timestamp of the reported checkpoint               |getCheckpointId(0) = 15U         |
/// |          |using the method getCheckpointId(), getCheckpointTimestamp()       |getCheckpointTimestamp(0) =      |
/// |          |                                                                   |0x12345678                       |
/// |          |                                                                   |getCheckpointId(1) = 16U         |
/// |          |                                                                   |getCheckpointTimestamp(1) =      |
/// |          |                                                                   |0x12345679                       |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// |  4       |Verify if reading of checkpoint ID and timestamp outside of        |getCheckpointId(bufferSize+1)=0U |
/// |          |the buffer range returns 0                                         |getCheckpointTimestamp(buffer    |
/// |          |                                                                   |Size+1) = 0U                     |
/// +----------+-------------------------------------------------------------------+---------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyGetCheckpointIDTimestamp)
{
    // 1
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState()).WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 2
    // Checkpoints with IDs 15, 16 was reported from the application, with dummy timestamps
    dataExchange_p->checkpointRingBuffer[0].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[0].timestamp = 0x12345678;
    dataExchange_p->checkpointRingBuffer[1].checkpointId = 16U;
    dataExchange_p->checkpointRingBuffer[1].timestamp = 0x12345679;

    // 3
    EXPECT_EQ(someSupervisedEntityIf_p->getCheckpointId(0), 15U);
    EXPECT_EQ(someSupervisedEntityIf_p->getCheckpointTimestamp(0), 0x12345678);
    EXPECT_EQ(someSupervisedEntityIf_p->getCheckpointId(1), 16U);
    EXPECT_EQ(someSupervisedEntityIf_p->getCheckpointTimestamp(1), 0x12345679);

    // 4
    EXPECT_EQ(someSupervisedEntityIf_p->getCheckpointId(k_numberOfCheckpointBufferElements + 1), 0U);
    EXPECT_EQ(someSupervisedEntityIf_p->getCheckpointTimestamp(k_numberOfCheckpointBufferElements + 1), 0U);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the reading of new checkpoint data for activate interface**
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
/// |  2       |Store a two checkpoint information (ID, timestamp) into the buffer |                               |
/// |          |Ringbuffer element 0: 15 ID, 12345678ns                            |                               |
/// |          |Ringbuffer element 1: 16 ID, 12345679ns                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  3       |Simulate RingBuffer Overflow                                       |2 Checkpoints are informed for |
/// |          |Call checkForNewData with max timestamp                            |Data loss event.               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  4       |Send the following process updates to the Interface                |                               |
/// |          |  - Status: init (try to activate)                                 |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  5       |Store a two checkpoint information (ID, timestamp) into the buffer |                               |
/// |          |Ringbuffer element 2: 15 ID, 12345678ns                            |                               |
/// |          |Ringbuffer element 3: 16 ID, 12345679ns                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  6       |Call checkForNewData with max timestamp and data loss event        |0 Checkpoints receive Data     |
/// |          |is pushed again to observers after the process restart.            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  7       |Create SupervisedEntityIfDaemon and attach 2 checkpoints           |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  8       |Send the following process updates to the Interface                |                               |
/// |          |  - Status: init                                                   |                               |
/// |          |  - Status: running                                                |                               |
/// |          |  - Status: sigterm                                                |                               |
/// |          |  - Status: off                                                    |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  9       |Store a two checkpoint information (ID, timestamp) into the buffer |                               |
/// |          |Ringbuffer element 0: 15 ID, 12345678ns                            |                               |
/// |          |Ringbuffer element 1: 16 ID, 12345679ns                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 10       |Call checkForNewData with max timestamp                            |2 Checkpoints receive Data     |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 11       |Create SupervisedEntityIfDaemon and attach 2 checkpoints           |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 12       |Send the following process updates to the Interface                |                               |
/// |          |  - Status: init                                                   |                               |
/// |          |  - Status: running                                                |                               |
/// |          |  - Status: sigterm                                                |                               |
/// |          |  - Status: off                                                    |                               |
/// |          |  - Status: init                                                   |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 13       |Call checkForNewData with max timestamp                            |0 Checkpoints receive Data     |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 14       |Store a two checkpoint information (ID, timestamp) into the buffer |                               |
/// |          |Ringbuffer element 0: 15 ID, 12345678ns                            |                               |
/// |          |Ringbuffer element 1: 16 ID, 12345679ns                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// | 15       |Call checkForNewData with max timestamp                            |2 Checkpoints receive Data     |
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
    dataExchange_p->checkpointRingBuffer[0].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[0].timestamp = 0x12345678;
    dataExchange_p->checkpointRingBuffer[1].checkpointId = 16U;
    dataExchange_p->checkpointRingBuffer[1].timestamp = 0x12345679;
    dataExchange_p->defaultData.checkpointRingBufferInfo.writeIndex = 2U;

    // 3
    dataExchange_p->checkpointRingBuffer[k_numberOfCheckpointBufferElements - 1].timestamp = 0xFFFFFFFF;

    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, setDataLossEvent(true)).Times(2);
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0)).Times(2);

    logCheck.capture();
    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);
    logCheck.expectLog(__LINE__, {LogCheck::WARNING, "data loss", "occurred"});

    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.overflow, true);

    // 4
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getState())
        .Times(1)
        .WillOnce(Return(ifexm::ProcessState::EProcState::init));
    someSupervisedEntityIf_p->updateData(*ifexm::s_mockProcessState_p);

    // 5
    dataExchange_p->checkpointRingBuffer[2].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[2].timestamp = 0x12345678;
    dataExchange_p->checkpointRingBuffer[3].checkpointId = 16U;
    dataExchange_p->checkpointRingBuffer[3].timestamp = 0x12345679;
    dataExchange_p->defaultData.checkpointRingBufferInfo.writeIndex = 4U;

    // 6
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, setDataLossEvent(true)).Times(2);
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0)).Times(2);

    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);

    // 7
    resetCommonConfig();
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 8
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

    // 9
    dataExchange_p->checkpointRingBuffer[0].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[0].timestamp = 0x12345678;
    dataExchange_p->checkpointRingBuffer[1].checkpointId = 16U;
    dataExchange_p->checkpointRingBuffer[1].timestamp = 0x12345679;
    dataExchange_p->defaultData.checkpointRingBufferInfo.writeIndex = 2U;

    // 10
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(4)
        .WillOnce(Return(15U))   // CheckpointId 15   1st loop
        .WillOnce(Return(16U))   // CheckpointId 16
        .WillOnce(Return(15U))   // CheckpointId 15   2nd loop
        .WillOnce(Return(16U));  // CheckpointId 16
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0x12345678));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0x12345679));

    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);
    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.overflow, false);
    EXPECT_EQ(dataExchange_p->checkpointRingBuffer[1].timestamp, 0U);
    EXPECT_EQ(dataExchange_p->checkpointRingBuffer[1].checkpointId, 0U);

    // 11
    resetCommonConfig();
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 12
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

    // 13
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0x12345678)).Times(0);
    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);

    // 14
    dataExchange_p->checkpointRingBuffer[0].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[0].timestamp = 0x12345678;
    dataExchange_p->checkpointRingBuffer[1].checkpointId = 16U;
    dataExchange_p->checkpointRingBuffer[1].timestamp = 0x12345679;
    dataExchange_p->defaultData.checkpointRingBufferInfo.writeIndex = 2U;

    // 15
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, getId())
        .Times(4)
        .WillOnce(Return(15U))   // CheckpointId 15   1st loop
        .WillOnce(Return(16U))   // CheckpointId 16
        .WillOnce(Return(15U))   // CheckpointId 15   2nd loop
        .WillOnce(Return(16U));  // CheckpointId 16
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0x12345678));
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(0x12345679));

    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);
    EXPECT_EQ(dataExchange_p->defaultData.checkpointRingBufferInfo.overflow, false);
    EXPECT_EQ(dataExchange_p->checkpointRingBuffer[1].timestamp, 0U);
    EXPECT_EQ(dataExchange_p->checkpointRingBuffer[1].checkpointId, 0U);
}

/// @page SupervisedEntityIfDaemonUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the reading of new checkpoint data for inactive interface**
///
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |Test Step |        Description                                                |    Expected Result            |
/// +==========+===================================================================+===============================+
/// |  Setup   |Create SupervisedEntityIfDaemon and attach 2 checkpoints           |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  1       |Store a two checkpoint information (ID, timestamp) into the buffer |                               |
/// |          |Ringbuffer element 0: 15 ID, 12345678ns                            |                               |
/// |          |Ringbuffer element 1: 16 ID, 12345679ns                            |                               |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// |  2       |Call checkForNewData with max timestamp                            |0 Checkpoints receive Data     |
/// +----------+-------------------------------------------------------------------+-------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfDaemon_UT, VerifyCheckForNewData_WithoutActivateRequest)
{
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);
    someSupervisedEntityIf_p->attachCheckpoint(*s_mockCheckpointObserver_p);

    // 1
    dataExchange_p->checkpointRingBuffer[0].checkpointId = 15U;
    dataExchange_p->checkpointRingBuffer[0].timestamp = 0x12345678;
    dataExchange_p->checkpointRingBuffer[1].checkpointId = 16U;
    dataExchange_p->checkpointRingBuffer[1].timestamp = 0x12345679;
    dataExchange_p->defaultData.checkpointRingBufferInfo.writeIndex = 2U;

    // 2
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, setDataLossEvent(_)).Times(0);
    EXPECT_CALL(*ifappl::s_mockCheckpointObserver_p, pushData(_)).Times(0);
    someSupervisedEntityIf_p->checkForNewData(UINT64_MAX);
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

    delete s_mockISafetyLogger_p;
    delete ifexm::s_mockProcessState_p;
    delete[] s_mockCheckpointObserverArray_p;

    return retval;
}

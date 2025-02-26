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
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfAppl.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;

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

using test::LogCheck;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of SupervisedEntityIfAppl class
///
/// @page SupervisedEntityIfApplUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SupervisedEntityIfAppl_UT
///      :id: TS_CLASS_SUPERVISED-ENTITY-IF-APPL
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IFAPPL
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of SupervisedEntityIfAppl class.
///
///
///      **Test Design**
///
///          Google test with mocked interfaces for SupervisedEntityIfAppl class.
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisedEntityIfApplUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class SupervisedEntityIfAppl_UT : public ::testing::Test
{
protected:
    SupervisedEntityIfAppl_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~SupervisedEntityIfAppl_UT()
    {
    }

    LogCheck logCheck;
};

/// @page SupervisedEntityIfApplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of the SupervisedEntityIfAppl class with a test structure for data exchange**
///
/// +----------+------------------------------------------------------------------------+------------------------------+
/// |Test Step |        Description                                                     |    Expected Result           |
/// +==========+========================================================================+==============================+
/// |  1       |Construct supervisedEntityIfAppl class with test data structure         |                              |
/// |          |with correct data exchange version                                      |                              |
/// +----------+------------------------------------------------------------------------+------------------------------+
/// |  2       |Report a checkpoint to prove given structure will be written            | Data structure ringbuffer    |
/// |          | checkpoint id: 41                                                      | [0] id: 41                   |
/// |          | timestamp: 69420ns                                                     | [0] timestamp: 69420         |
/// +----------+------------------------------------------------------------------------+------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfAppl_UT, VerifyConstruction)
{
    struct DataExchange
    {
        ifappl::SupervisedEntityHeader defaultData;
        ifappl::CheckpointBufferElement checkpointRingBuffer[42U];
    };

    DataExchange dataExchange;

    // Valid data exchange
    dataExchange.defaultData.dataExchangeVersionInfo.majorVersion = ifappl::k_supEntityDataExchangeMajorVersion;
    dataExchange.defaultData.dataExchangeVersionInfo.minorVersion = ifappl::k_supEntityDataExchangeMinorVersion;
    dataExchange.defaultData.dataExchangeVersionInfo.bugfixVersion = ifappl::k_supEntityDataExchangeBugfixVersion;
    dataExchange.defaultData.checkpointRingBufferInfo.overflow = false;
    dataExchange.defaultData.checkpointRingBufferInfo.size = 42U;
    dataExchange.defaultData.checkpointRingBufferInfo.writeIndex = 0U;
    dataExchange.defaultData.globalSupervisionStatus = 0U;

    // Construction of the object
    ifappl::SupervisedEntityIfAppl someSupervisedEntityIf(&dataExchange.defaultData);

    timers::mockReturnValueGetMonotonicSystemClock = 0x69420;
    someSupervisedEntityIf.reportCheckpoint(41U);

    EXPECT_EQ(dataExchange.checkpointRingBuffer[0].checkpointId, 41);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[0].timestamp, 0x69420);
}

/// @page SupervisedEntityIfApplUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify reporting of checkpoint with its timestamp**
///
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |Test Step |        Description                                                |    Expected Result               |
/// +==========+===================================================================+==================================+
/// |  1       |Construct supervisedEntityIfAppl class with test data structure    |                                  |
/// |          |with incorrect data exchange version                               |                                  |
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |  2       | Try to report a checkpoint                                        | report checkpoint fails          |
/// |          | checkpoint id: 42                                                 | write index not increased        |
/// |          | timestamp: 10ms                                                   |                                  |
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |  3       |Construct supervisedEntityIfAppl class with test data structure    |                                  |
/// |          |with corret    data exchange version                               |                                  |
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |  4       | Report checkpoint                                                 | report checkpoint successful     |
/// |          | checkpoint id: 0x0                                                | Data structure ringbuffer        |
/// |          | timestamp: 0x0                                                    | write index: 1                   |
/// |          |                                                                   | [0] id: 0x0                      |
/// |          |                                                                   | [0] timestamp: 0x0               |
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |  5       | Report checkpoint                                                 | report checkpoint successful     |
/// |          | checkpoint id: 0xFFFFFFFF                                         | Data structure ringbuffer        |
/// |          | timestamp: 0xFFFFFFFFFFFFFFFF                                     | write index: 2                   |
/// |          |                                                                   | [1] id: 0xFFFFFFFF               |
/// |          |                                                                   | [1] timestamp: 0xFFFFFFFFFFFFFFFF|
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |  6       | Report checkpoint                                                 | report checkpoint successful     |
/// |          | checkpoint id: 0xA5A5A5A5                                         | Data structure ringbuffer        |
/// |          | timestamp: 0x42BEEF42BEEF42                                       | write index: 3                   |
/// |          |                                                                   | [2] id: 0xA5A5A5A5               |
/// |          |                                                                   | [2] timestamp: 0x42BEEF42BEEF42  |
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |  7       | Report checkpoint                                                 | report checkpoint successful     |
/// |          | checkpoint id: 0x0                                                | Data structure ringbuffer        |
/// |          | timestamp: 0x8888888888888888                                     | write index: 4                   |
/// |          |                                                                   | [3] id: 0x0                      |
/// |          |                                                                   | [3] timestamp: 0x8888888888888888|
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |  8       | Simulate overflow detected by daemon (flag set to true)           | report checkpoint failed         |
/// |          | Try to report a checkpoint                                        | Data structure ringbuffer        |
/// |          | checkpoint id: 0x0                                                | write index: 4                   |
/// |          | timestamp: 0x0                                                    | [4] id: not changed              |
/// |          |                                                                   | [4] timestamp: not changed       |
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIfAppl_UT, VerifyReportCheckpoint)
{
    const uint16_t k_buffersize{10};
    struct DataExchange
    {
        ifappl::SupervisedEntityHeader defaultData;
        ifappl::CheckpointBufferElement checkpointRingBuffer[10U];
    };
    DataExchange dataExchange;

    // Incompatible version
    dataExchange.defaultData.dataExchangeVersionInfo.majorVersion = 69U;
    dataExchange.defaultData.dataExchangeVersionInfo.minorVersion = 42U;
    dataExchange.defaultData.dataExchangeVersionInfo.bugfixVersion = 0U;
    dataExchange.defaultData.checkpointRingBufferInfo.overflow = false;
    dataExchange.defaultData.checkpointRingBufferInfo.size = k_buffersize;
    dataExchange.defaultData.checkpointRingBufferInfo.writeIndex = 0;

    logCheck.capture();
    ifappl::SupervisedEntityIfAppl wrongVersionSupervisedEntityIf(&dataExchange.defaultData);
    logCheck.expectLog(__LINE__, {LogCheck::WARNING, "Incompatible data structure"}, true /*permissive*/);

    timers::mockReturnValueGetMonotonicSystemClock = 10U * 1000 * 1000;

    EXPECT_EQ(wrongVersionSupervisedEntityIf.reportCheckpoint(42U), false);
    EXPECT_EQ(dataExchange.defaultData.checkpointRingBufferInfo.writeIndex, 0U);

    // Ring buffer has not overflown
    dataExchange.defaultData.dataExchangeVersionInfo.majorVersion = ifappl::k_supEntityDataExchangeMajorVersion;
    dataExchange.defaultData.dataExchangeVersionInfo.minorVersion = ifappl::k_supEntityDataExchangeMinorVersion;

    ifappl::SupervisedEntityIfAppl someSupervisedEntityIf(&dataExchange.defaultData);

    // Test min values
    // Assure non 0 values before reporting
    dataExchange.checkpointRingBuffer[0].checkpointId = 42U;
    dataExchange.checkpointRingBuffer[0].timestamp = 42U;
    timers::mockReturnValueGetMonotonicSystemClock = 0x0;

    EXPECT_EQ(someSupervisedEntityIf.reportCheckpoint(0x0), true);
    EXPECT_EQ(dataExchange.defaultData.checkpointRingBufferInfo.writeIndex, 1U);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[0].checkpointId, 0);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[0].timestamp, 0);

    // Test max values
    timers::mockReturnValueGetMonotonicSystemClock = 0xFFFFFFFFFFFFFFFF;
    EXPECT_EQ(someSupervisedEntityIf.reportCheckpoint(0xFFFFFFFF), true);
    EXPECT_EQ(dataExchange.defaultData.checkpointRingBufferInfo.writeIndex, 2U);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[1].checkpointId, 0xFFFFFFFF);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[1].timestamp, 0xFFFFFFFFFFFFFFFF);

    // Test some mid value
    timers::mockReturnValueGetMonotonicSystemClock = 0x42BEEF42BEEF42;
    EXPECT_EQ(someSupervisedEntityIf.reportCheckpoint(0xA5A5A5A5), true);
    EXPECT_EQ(dataExchange.defaultData.checkpointRingBufferInfo.writeIndex, 3U);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[2].checkpointId, 0xA5A5A5A5);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[2].timestamp, 0x42BEEF42BEEF42);

    // Another mid value
    timers::mockReturnValueGetMonotonicSystemClock = 0x8888888888888888;
    EXPECT_EQ(someSupervisedEntityIf.reportCheckpoint(0x0), true);
    EXPECT_EQ(dataExchange.defaultData.checkpointRingBufferInfo.writeIndex, 4U);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[3].checkpointId, 0x0);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[3].timestamp, 0x8888888888888888);

    // Ring buffer has overflown
    dataExchange.defaultData.checkpointRingBufferInfo.overflow = true;
    // Assure non 0 values before reporting
    dataExchange.checkpointRingBuffer[4].checkpointId = 23U;
    dataExchange.checkpointRingBuffer[4].timestamp = 23U;
    timers::mockReturnValueGetMonotonicSystemClock = 0x200;

    EXPECT_EQ(someSupervisedEntityIf.reportCheckpoint(0x0), false);
    EXPECT_EQ(dataExchange.defaultData.checkpointRingBufferInfo.writeIndex, 4U);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[4].checkpointId, 23U);
    EXPECT_EQ(dataExchange.checkpointRingBuffer[4].timestamp, 23U);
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

    return retval;
}

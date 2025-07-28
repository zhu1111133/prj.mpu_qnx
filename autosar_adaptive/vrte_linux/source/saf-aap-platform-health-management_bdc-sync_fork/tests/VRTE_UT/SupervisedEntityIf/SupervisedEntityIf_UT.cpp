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

#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIf.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf::ifappl;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of SupervisedEntityIf class
///
/// @page SupervisedEntityIfUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SupervisedEntityIf_UT
///      :id: TS_CLASS_SUPERVISED-ENTITY-IF
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IFAPPL
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of SupervisedEntityIf class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for SupervisedEntityIf class.
///
///      **Test cases**
///
///      .. doxygenpage:: SupervisedEntityIfUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

// Provide access to protected elements of class under test
class SupervisedEntityIfTestWrapper : public SupervisedEntityIf
{
public:
    explicit SupervisedEntityIfTestWrapper(SupervisedEntityHeader* const f_sharedMemoryStartLocation_p) :
        SupervisedEntityIf(f_sharedMemoryStartLocation_p)
    {
    }

    SupervisedEntityHeader* publishDefaultDataExchange(void)
    {
        return dataExchangeHeader_p;
    }

    CheckpointBufferElement* publishGetCheckpointBufferElement(const uint16_t f_ringBufferindex) const
    {
        return getCheckpointBufferElement(f_ringBufferindex);
    }

    VersionInfo& publishDataExchangeVersionInfo(void) const
    {
        return getDataExchangeVersionInfo();
    }
};

class SupervisedEntityIf_UT : public ::testing::Test
{
protected:
    SupervisedEntityIf_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~SupervisedEntityIf_UT()
    {
    }
};

/// @page SupervisedEntityIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of the SupervisedEntityIf class with a test structure for default data
/// exchange**
///
/// +----------+---------------------------------------------------------------------+------------------------------+
/// |Test Step |        Description                                                  |    Expected Result           |
/// +==========+=====================================================================+==============================+
/// |  1       | Create an example structure which contains the default data         |                              |
/// |          |                                                                     |                              |
/// |          |                                                                     |                              |
/// +----------+---------------------------------------------------------------------+------------------------------+
/// |  2       | Create an object of SupervisedEntityIf class by passing             |                              |
/// |          | the reference of default object                                     |                              |
/// |          |                                                                     |                              |
/// |          |                                                                     |                              |
/// +----------+---------------------------------------------------------------------+------------------------------+
/// |  3       | Verify if the pointer member variable of the class points to        | publishDefaultDataExchange() |
/// |          | the same example structure                                          | =&testData                   |
/// |          |                                                                     |                              |
/// |          |                                                                     |                              |
/// +----------+---------------------------------------------------------------------+------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIf_UT, VerifyConstruction)
{
    SupervisedEntityHeader testData;
    SupervisedEntityIfTestWrapper supervisedEntityIf(&testData);

    EXPECT_EQ(supervisedEntityIf.publishDefaultDataExchange(), &testData);
}

/// @page SupervisedEntityIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the size of data exchange calculated by SupervisedEntityIf class**
/// **and the alignment of the internal structures**
///
/// +----------+-----------------------------------------------------------+-------------------------------------------+
/// |Test Step |        Description                                        |    Expected Result                        |
/// +==========+===========================================================+===========================================+
/// |  1       | Create an example structure which contains the default    |                                           |
/// |          | data and a fixed number of checkpoint ring buffer         |                                           |
/// |          | elements                                                  |                                           |
/// +----------+-----------------------------------------------------------+-------------------------------------------+
/// |  2       | Verify if the size of the data exchange calculated by     | Equals sizeOf(ExampleDataExchange)        |
/// |          | SupervisedEntityIf class is the same as the overall size  |                                           |
/// |          | of the example data structure                             |                                           |
/// |          |                                                           |                                           |
/// +----------+-----------------------------------------------------------+-------------------------------------------+
/// |  3       | Verify if all the internal structures are 8-bytes aligned | | SupervisedEntityHeader(8-byte aligned)  |
/// |          |                                                           | | CheckpointBufferElement(8-byte aligned) |
/// |          |                                                           | | ExampleDataExchange(8-byte aligned)     |
/// |          |                                                           |                                           |
/// +----------+-----------------------------------------------------------+-------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIf_UT, VerifyCalculateSizeDataExchange)
{
    struct ExampleDataExchange
    {
        SupervisedEntityHeader defaultData;
        CheckpointBufferElement checkpointRingBuffer[100U];
    };

    uint32_t calculatedSize{0};
    calculatedSize = SupervisedEntityIf::calculateSizeOfDataExchange(100U);

    EXPECT_EQ(alignof(SupervisedEntityHeader), 8);
    EXPECT_EQ(alignof(CheckpointBufferElement), 8);
    EXPECT_EQ(alignof(ExampleDataExchange), 8);
    EXPECT_EQ(calculatedSize, sizeof(ExampleDataExchange));
}

/// @page SupervisedEntityIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the setting of the size of Ring buffer**
///
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |Test Step |        Description                                                |    Expected Result               |
/// +==========+===================================================================+==================================+
/// |  1       | Create an example structure which contains the default data       |                                  |
/// |          |                                                                   |                                  |
/// |          |                                                                   |                                  |
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |  2       | Create an object of SupervisedEntityIf class by passing           |                                  |
/// |          | the reference of default object                                   |                                  |
/// |          |                                                                   |                                  |
/// |          |                                                                   |                                  |
/// +----------+-------------------------------------------------------------------+----------------------------------+
/// |  3       |Verify if size of the checkpoint ring buffer is always set         |checkpointRingBufferInfo.size     |
/// |          |to what is specified in the call of setCheckpointBufferSize() with |is obtained as 0U, 0x7000,        |
/// |          |Low(0U), Mid(0x7000), Max(UINT16_MAX) values                       |UINT16_MAX respectively           |
/// +----------+-------------------------------------------------------------------+----------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIf_UT, VerifySetCheckpointBufferSize)
{
    SupervisedEntityHeader testData;
    SupervisedEntityIf supervisedEntityIf(&testData);

    // Min uint16_t value
    // 0 although not a meaningful value is also tolerated as this function is only used internally.
    // Therefore assignment to a safe minimum ring buffer size is explicitly not done.
    supervisedEntityIf.setCheckpointBufferSize(0U);
    EXPECT_EQ(testData.checkpointRingBufferInfo.size, 0U);

    // Mid uint16_t value
    supervisedEntityIf.setCheckpointBufferSize(0x7000);
    EXPECT_EQ(testData.checkpointRingBufferInfo.size, 0x7000);

    // Max uint16_t value
    supervisedEntityIf.setCheckpointBufferSize(UINT16_MAX);
    EXPECT_EQ(testData.checkpointRingBufferInfo.size, UINT16_MAX);
}

/// @page SupervisedEntityIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if the proper checkpoint ring buffer element can be fetched**
/// **from the SupervisedEntityIf class object by providing the index of the ring buffer**
///
/// +----------+---------------------------------------------------------------------+------------------------------+
/// |Test Step |        Description                                                  |    Expected Result           |
/// +==========+=====================================================================+==============================+
/// |  1       | Create an example structure which contains the default data         |                              |
/// |          | and a fixed number of checkpoint ring buffer elements               |                              |
/// |          |                                                                     |                              |
/// +----------+---------------------------------------------------------------------+------------------------------+
/// |  2       | Initialize a few checkpoint buffer entries with dummy checkpoint ID |                              |
/// |          | and timestamp info                                                  |                              |
/// |          |                                                                     |                              |
/// |          |                                                                     |                              |
/// +----------+---------------------------------------------------------------------+------------------------------+
/// |  3       | Access the checkpoint buffer by providing the index                 |                              |
/// |          |                                                                     |                              |
/// |          |                                                                     |                              |
/// +----------+---------------------------------------------------------------------+------------------------------+
/// |  4       | Verify if the same checkpoint ID and timestamp are stored in the    |checkpointId is set           |
/// |          | provided ring buffer index, which were initialized in point 2       |timestamp is set              |
/// |          |                                                                     |                              |
/// +----------+---------------------------------------------------------------------+------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIf_UT, VerifyGetCheckpointBufferElement)
{
    struct ExampleDataExchange
    {
        SupervisedEntityHeader defaultData;
        CheckpointBufferElement checkpointRingBuffer[100U];
    };

    CheckpointBufferElement* ringBufferElement_p;

    ExampleDataExchange exampleDataExchange;
    SupervisedEntityIfTestWrapper supervisedEntityIf(&exampleDataExchange.defaultData);

    exampleDataExchange.checkpointRingBuffer[0].checkpointId = 0U;
    exampleDataExchange.checkpointRingBuffer[0].timestamp = 42U;
    ringBufferElement_p = supervisedEntityIf.publishGetCheckpointBufferElement(0);
    EXPECT_EQ(ringBufferElement_p->checkpointId, exampleDataExchange.checkpointRingBuffer[0].checkpointId);
    EXPECT_EQ(ringBufferElement_p->timestamp, exampleDataExchange.checkpointRingBuffer[0].timestamp);

    exampleDataExchange.checkpointRingBuffer[99].checkpointId = 0xA5A5A5A5U;
    exampleDataExchange.checkpointRingBuffer[99].timestamp = 0x4444444488888888U;
    ringBufferElement_p = supervisedEntityIf.publishGetCheckpointBufferElement(99);
    EXPECT_EQ(ringBufferElement_p->checkpointId, exampleDataExchange.checkpointRingBuffer[99].checkpointId);
    EXPECT_EQ(ringBufferElement_p->timestamp, exampleDataExchange.checkpointRingBuffer[99].timestamp);
}

/// @page SupervisedEntityIfUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify if the initialized version information of the data exchange for Supervised entity**
/// **interface can be read from the object of SupervisedEntityIf class**
///
/// +----------+----------------------------------------------------------------+--------------------------------------+
/// |Test Step |        Description                                             |    Expected Result                   |
/// +==========+================================================================+======================================+
/// |  1       | Create an example structure which contains the default data    |                                      |
/// |          |                                                                |                                      |
/// |          |                                                                |                                      |
/// +----------+----------------------------------------------------------------+--------------------------------------+
/// |  2       | Initialize the version information in the example structure    |                                      |
/// |          | for three cases - lower limit of uint16_t, middle value of     |                                      |
/// |          | uint16_t and upper limit of uint16_t                           |                                      |
/// |          |                                                                |                                      |
/// +----------+----------------------------------------------------------------+--------------------------------------+
/// |  3       | Read and verify if the read version info elements are the same |publishDataExchangeVersionInfo()      |
/// |          | as initialised                                                 | | Major, Minor, Bugfix               |
/// |          |                                                                | | 0U, 0U, 0U                         |
/// |          |                                                                | | 1000U, 1500U, 2000U                |
/// |          |                                                                | | UINT16_MAX, UINT16_MAX, UINT16_MAX |
/// +----------+----------------------------------------------------------------+--------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(SupervisedEntityIf_UT, VerifyGetDataExchangeVersionInfo)
{
    SupervisedEntityHeader defaultData;
    SupervisedEntityIfTestWrapper supervisedEntityIf(&defaultData);

    // ********** Test of lower limit of the version info elements (uint16_t) ****************************
    defaultData.dataExchangeVersionInfo.majorVersion = 0U;
    defaultData.dataExchangeVersionInfo.minorVersion = 0U;
    defaultData.dataExchangeVersionInfo.bugfixVersion = 0U;

    EXPECT_EQ(supervisedEntityIf.publishDataExchangeVersionInfo().majorVersion, 0U);
    EXPECT_EQ(supervisedEntityIf.publishDataExchangeVersionInfo().minorVersion, 0U);
    EXPECT_EQ(supervisedEntityIf.publishDataExchangeVersionInfo().bugfixVersion, 0U);

    // ********** Test of mid-range values of the version info (uint16_t) ****************************
    defaultData.dataExchangeVersionInfo.majorVersion = 1000U;
    defaultData.dataExchangeVersionInfo.minorVersion = 1500U;
    defaultData.dataExchangeVersionInfo.bugfixVersion = 2000U;

    EXPECT_EQ(supervisedEntityIf.publishDataExchangeVersionInfo().majorVersion, 1000U);
    EXPECT_EQ(supervisedEntityIf.publishDataExchangeVersionInfo().minorVersion, 1500U);
    EXPECT_EQ(supervisedEntityIf.publishDataExchangeVersionInfo().bugfixVersion, 2000U);

    // ********** Test of upper limit of the version info elements (uint16_t) ****************************
    defaultData.dataExchangeVersionInfo.majorVersion = UINT16_MAX;
    defaultData.dataExchangeVersionInfo.minorVersion = UINT16_MAX;
    defaultData.dataExchangeVersionInfo.bugfixVersion = UINT16_MAX;

    EXPECT_EQ(supervisedEntityIf.publishDataExchangeVersionInfo().majorVersion, UINT16_MAX);
    EXPECT_EQ(supervisedEntityIf.publishDataExchangeVersionInfo().minorVersion, UINT16_MAX);
    EXPECT_EQ(supervisedEntityIf.publishDataExchangeVersionInfo().bugfixVersion, UINT16_MAX);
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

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

#include "IfAppl_RingBufferHelper.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf::ifappl;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of RingBufferHelper class
///
/// @page RingBufferHelperUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: RingBufferHelper_UT
///      :id: TS_CLASS_RING-BUFFER-HELPER
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IFAPPL
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of RingBufferHelper class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for RingBufferHelper class.
///
///      **Test cases**
///
///      .. doxygenpage:: RingBufferHelperUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

// Provide access to protected elements of class under test
class RingBufferHelperTestWrapper final : public RingBufferHelper
{
public:
    explicit RingBufferHelperTestWrapper(RingBufferInfo& f_ringBufferInfo_r);
    ~RingBufferHelperTestWrapper() = default;

    uint16_t getIncrementedIndex(const uint16_t f_index);
};

RingBufferHelperTestWrapper::RingBufferHelperTestWrapper(RingBufferInfo& f_ringBufferInfo_r) :
    RingBufferHelper(f_ringBufferInfo_r)
{
}

uint16_t RingBufferHelperTestWrapper::getIncrementedIndex(const uint16_t f_index)
{
    return getIndexIncrement(f_index);
}

class RingBufferHelper_UT : public ::testing::Test
{
protected:
    RingBufferHelper_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~RingBufferHelper_UT()
    {
    }
};

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of RingBufferHelper class**
///
/// +----------+---------------------------------------------------------------------+------------------------+
/// |Test Step |        Description                                                  |    Expected Result     |
/// +==========+=====================================================================+========================+
/// |  1       | Create an object of the RingBufferInfo structure                    |                        |
/// |          | containing some random data                                         |                        |
/// |          |                                                                     |                        |
/// |          |                                                                     |                        |
/// +----------+---------------------------------------------------------------------+------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing               |                        |
/// |          | the reference of RingBufferInfo object                              |                        |
/// |          |                                                                     |                        |
/// |          |                                                                     |                        |
/// +----------+---------------------------------------------------------------------+------------------------+
/// |  3       | Verify the initialized values of the members of RingBufferHelper    | | getSize() = 5        |
/// |          | class                                                               | | getReadIndex() = 0   |
/// |          |                                                                     |                        |
/// |          |                                                                     |                        |
/// +----------+---------------------------------------------------------------------+------------------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyConstruction)
{
    RingBufferInfo ringBufferInfo;

    // Dummy data stored in RingBufferInfo class
    ringBufferInfo.overflow = true;
    ringBufferInfo.size = 5U;
    ringBufferInfo.writeIndex = 12U;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    // Verify if the RingBufferInfo variables are not modified in
    // the constructor of RingBufferHelper class
    EXPECT_EQ(ringBufferInfo.overflow, true);
    EXPECT_EQ(ringBufferInfo.size, 5U);
    EXPECT_EQ(ringBufferInfo.writeIndex, 12U);

    // Verify if the internal 'size' element of RingBufferHelper class
    // is initialized with the contents of ringBufferInfo.size
    // in the constructor
    EXPECT_EQ(ringBufferHelper.getSize(), 5U);
    EXPECT_EQ(ringBufferHelper.getReadIndex(), 0U);
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify initialization of the "size" elements of RingBufferInfo structure and RingBufferHelper class**
///
/// +----------+-------------------------------------------------------------+-----------------------------+
/// |Test Step |        Description                                          |    Expected Result          |
/// +==========+=============================================================+=============================+
/// |  1       | Create an object of the RingBufferInfo structure            |                             |
/// |          | containing some random size value                           |                             |
/// |          |                                                             |                             |
/// |          |                                                             |                             |
/// +----------+-------------------------------------------------------------+-----------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing       |                             |
/// |          | the reference of RingBufferInfo object                      |                             |
/// |          |                                                             |                             |
/// |          |                                                             |                             |
/// +----------+-------------------------------------------------------------+-----------------------------+
/// |  3       | Call the method setSize() with a different size values      |                             |
/// |          | (10U, 0U, UINT16_MAX)                                       |                             |
/// |          |                                                             |                             |
/// +----------+-------------------------------------------------------------+--------------+--------------+
/// |  4       | Verify the "size" elements of RingBufferInfo structure and  | .getSize()   |              |
/// |          | RingBufferHelper class are changed to the new size          | | 10         | | 10         |
/// |          |                                                             | | 0          | | 0          |
/// |          |                                                             | | UINT16_MAX | | UINT16_MAX |
/// +----------+-------------------------------------------------------------+--------------+--------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifySetSize)
{
    RingBufferInfo ringBufferInfo;

    // Dummy data stored in RingBufferInfo class
    ringBufferInfo.size = 5U;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    // ******* Test middle range value of the size ********
    uint16_t newSize{10U};

    ringBufferHelper.setSize(newSize);

    EXPECT_EQ(ringBufferHelper.getSize(), newSize);
    EXPECT_EQ(ringBufferInfo.size, newSize);

    // ******* Test middle range value of the size ********
    newSize = 0U;

    ringBufferHelper.setSize(newSize);

    EXPECT_EQ(ringBufferHelper.getSize(), newSize);
    EXPECT_EQ(ringBufferInfo.size, newSize);

    // ******* Test max range value of the size ********
    newSize = UINT16_MAX;

    ringBufferHelper.setSize(newSize);

    EXPECT_EQ(ringBufferHelper.getSize(), newSize);
    EXPECT_EQ(ringBufferInfo.size, newSize);
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the reading of readIndex element of RingBufferHelper class**
///
/// +----------+-------------------------------------------------------------+----------------------+
/// |Test Step |        Description                                          |    Expected Result   |
/// +==========+=============================================================+======================+
/// |  1       | Create an object of the RingBufferInfo structure            |                      |
/// |          | containing some random size value                           |                      |
/// |          |                                                             |                      |
/// |          |                                                             |                      |
/// +----------+-------------------------------------------------------------+----------------------+
/// |  2       | Create an object of RingBufferHelper class by passing       |                      |
/// |          | the reference of RingBufferInfo object                      |                      |
/// |          |                                                             |                      |
/// |          |                                                             |                      |
/// +----------+-------------------------------------------------------------+----------------------+
/// |  3       | Call the method getReadIndex()                              |                      |
/// |          |                                                             |                      |
/// |          |                                                             |                      |
/// +----------+-------------------------------------------------------------+----------------------+
/// |  4       | Verify the value of readIndex after construction            | | getReadIndex() = 0 |
/// |          |                                                             |                      |
/// |          |                                                             |                      |
/// |          |                                                             |                      |
/// +----------+-------------------------------------------------------------+----------------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyGetReadIndex)
{
    RingBufferInfo ringBufferInfo;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    EXPECT_EQ(ringBufferHelper.getReadIndex(), 0U);

   /// @todo Validate the max value of the readIndex
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the reading of writeIndex element of RingBufferInfo type by RingBufferHelper class**
///
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |Test Step |        Description                                          |    Expected Result                   |
/// +==========+=============================================================+======================================+
/// |  1       | Create an object of the RingBufferInfo structure            |                                      |
/// |          | with dummy values of writeIndex                             |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing       |                                      |
/// |          | the reference of RingBufferInfo object                      |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  3       | Call the method getWriteIndex()                             |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  4       | Verify that the value of writeIndex is the same as in       | | low: getWriteIndex() = 0           |
/// |          | RingBufferInfo type for low,mid and max values              | | mid: getWriteIndex() = 12          |
/// |          |                                                             | | max: getWriteIndex() = UINT16_MAX  |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyGetWriteIndex)
{
    RingBufferInfo ringBufferInfo;

    // ******* Test minimum value of the write index ********
    ringBufferInfo.writeIndex = 0U;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    EXPECT_EQ(ringBufferHelper.getWriteIndex(), 0U);

    // ******* Test middle range value of the write index ********
    ringBufferInfo.writeIndex = 12U;

    RingBufferHelper ringBufferHelper_2(ringBufferInfo);

    EXPECT_EQ(ringBufferHelper_2.getWriteIndex(), 12U);

    // ******* Test maximum value of the write index ********
    ringBufferInfo.writeIndex = UINT16_MAX;

    RingBufferHelper ringBufferHelper_3(ringBufferInfo);

    EXPECT_EQ(ringBufferHelper_3.getWriteIndex(), UINT16_MAX);
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify decrement of the given index**
///
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |Test Step |        Description                                          |    Expected Result                   |
/// +==========+=============================================================+======================================+
/// |  1       | Create an object of the RingBufferInfo structure            |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing       |                                      |
/// |          | the reference of RingBufferInfo object                      |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  3       | Initialize the size of the Ring buffer to 10                |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  4       | Verify if the call of getIndexDecrement() with a            |getIndexDecrement(0) = 9              |
/// |          | index parameter 0 returns a value which is (size - 1)       |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  5       | Verify if the call of getIndexDecrement() with a            |getIndexDecrement(5) = 4              |
/// |          | index parameter other than 0 returns a value which          |                                      |
/// |          | is (index - 1)                                              |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyGetIndexDecrement)
{
    RingBufferInfo ringBufferInfo;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    uint16_t newSize{10U};

    ringBufferHelper.setSize(newSize);

    EXPECT_EQ(ringBufferHelper.getIndexDecrement(0U), (newSize - 1));
    EXPECT_EQ(ringBufferHelper.getIndexDecrement(5U), 4U);
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify increment of the given index**
///
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |Test Step |        Description                                          |    Expected Result                   |
/// +==========+=============================================================+======================================+
/// |  1       | Create an object of the RingBufferInfo structure            |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing       |                                      |
/// |          | the reference of RingBufferInfo object                      |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  3       | Initialize the size of the Ring buffer to 10                |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  4       | Verify if the call of getIndexDecrement() with a            |getIndexDecrement(9U) = 0             |
/// |          | index parameter (size - 1) returns 0                        |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  5       | Verify if the call of getIndexDecrement() with a            |getIndexDecrement(5U) = 6             |
/// |          | index parameter other than (size - 1) returns               |                                      |
/// |          | (index + 1)                                                 |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyGetIndexIncrement)
{
    RingBufferInfo ringBufferInfo;

    RingBufferHelperTestWrapper ringBufferHelper(ringBufferInfo);

    uint16_t newSize{10U};
    uint16_t incrementedIndex{9U};

    ringBufferHelper.setSize(newSize);

    EXPECT_EQ(ringBufferHelper.getIncrementedIndex(incrementedIndex), 0U);
    EXPECT_EQ(ringBufferHelper.getIncrementedIndex(5U), 6U);
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify difference of the given indices based on conditions**
///
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |Test Step |        Description                                          |    Expected Result                   |
/// +==========+=============================================================+======================================+
/// |  1       | Create an object of the RingBufferInfo structure            |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing       |                                      |
/// |          | the reference of RingBufferInfo object                      |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  3       | Initialize the size of the Ring buffer to 10                |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  4       | Verify the calculated index difference based on the         |                                      |
/// |          | mentioned scenarios                                         |                                      |
/// |          | | start index <= end index (3,7)                            | | getIndexDifference() = 4           |
/// |          | | start index > end index  (7,3)                            | | getIndexDifference() = 6           |
/// +----------+-------------------------------------------------------------+--------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyGetIndexDifference)
{
    RingBufferInfo ringBufferInfo;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    uint16_t newSize{10U};

    ringBufferHelper.setSize(newSize);

    // ************ When start index <= end index *********************************
    uint16_t startIndex{3U};
    uint16_t endIndex{7U};
    uint16_t expectedIndexDiff{static_cast<uint16_t>(endIndex - startIndex)};

    EXPECT_EQ(ringBufferHelper.getIndexDifference(startIndex, endIndex), expectedIndexDiff);

    // ************ When start index > end index *********************************
    startIndex = 7U;
    endIndex = 3U;
    expectedIndexDiff = static_cast<uint16_t>(newSize + endIndex - startIndex);

    EXPECT_EQ(ringBufferHelper.getIndexDifference(startIndex, endIndex), expectedIndexDiff);
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify difference of the given indices based on conditions**
///
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |Test Step |        Description                                          |    Expected Result                   |
/// +==========+=============================================================+======================================+
/// |  1       | Create an object of the RingBufferInfo structure            |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing       |                                      |
/// |          | the reference of RingBufferInfo object                      |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  3       | Initialize the size of the Ring buffer to 10                |                                      |
/// |          |                                                             |                                      |
/// |          |                                                             |                                      |
/// +----------+-------------------------------------------------------------+--------------------------------------+
/// |  4       | Verify if the read index is incremented when the method     | getReadIndex() returns 0, 1 and 2    |
/// |          | incrementReadIndex() is called thrice                       | respectively                         |
/// +----------+-------------------------------------------------------------+--------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyIncrementReadIndex)
{
    RingBufferInfo ringBufferInfo;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    uint16_t newSize{10U};

    ringBufferHelper.setSize(newSize);

    EXPECT_EQ(ringBufferHelper.getReadIndex(), 0U);

    ringBufferHelper.incrementReadIndex();

    EXPECT_EQ(ringBufferHelper.getReadIndex(), 1U);

    ringBufferHelper.incrementReadIndex();

    EXPECT_EQ(ringBufferHelper.getReadIndex(), 2U);
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify difference of the given indices based on conditions**
///
/// +----------+-------------------------------------------------------------+---------------------------------+
/// |Test Step |        Description                                          |    Expected Result              |
/// +==========+=============================================================+=================================+
/// |  1       | Create an object of the RingBufferInfo structure            |                                 |
/// |          |                                                             |                                 |
/// |          |                                                             |                                 |
/// +----------+-------------------------------------------------------------+---------------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing       |                                 |
/// |          | the reference of RingBufferInfo object                      |                                 |
/// |          |                                                             |                                 |
/// |          |                                                             |                                 |
/// +----------+-------------------------------------------------------------+-------------------+-------------+
/// |  3       | Verify if the write index(3) is incremented when the method | | getWriteIndex() | | writeIndex|
/// |          | incrementWriteIndex() is called twice                       | | 3               | | 3         |
/// |          |                                                             | | 4               | | 4         |
/// |          |                                                             | | 5               | | 5         |
/// +----------+-------------------------------------------------------------+-------------------+-------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyIncrementWriteIndex)
{
    RingBufferInfo ringBufferInfo;
    ringBufferInfo.writeIndex = 3U;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    uint16_t newSize{10U};
    ringBufferHelper.setSize(newSize);

    EXPECT_EQ(ringBufferHelper.getWriteIndex(), 3U);

    ringBufferHelper.incrementWriteIndex();

    EXPECT_EQ(ringBufferHelper.getWriteIndex(), 4U);
    EXPECT_EQ(ringBufferInfo.writeIndex, 4U);

    ringBufferHelper.incrementWriteIndex();

    EXPECT_EQ(ringBufferHelper.getWriteIndex(), 5U);
    EXPECT_EQ(ringBufferInfo.writeIndex, 5U);
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the operations getOverflowIndication() and setOverflowIndication()**
///
/// +----------+-------------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                    |    Expected Result                         |
/// +==========+=======================================================+============================================+
/// |  1       | Create an object of the RingBufferInfo structure      |                                            |
/// |          |                                                       |                                            |
/// |          |                                                       |                                            |
/// +----------+-------------------------------------------------------+--------------------------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing |                                            |
/// |          | the reference of RingBufferInfo object                |                                            |
/// |          |                                                       |                                            |
/// |          |                                                       |                                            |
/// +----------+-------------------------------------------------------+--------------------------------------------+
/// |  3       | Verify if the overflow condition is set to true       |ringBufferHelper.getOverflowIndication()    |
/// |          | when setOverflowIndication() is called                |is true,                                    |
/// |          |                                                       |ringBufferInfo.overflow is true             |
/// |          |                                                       |                                            |
/// +----------+-------------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyOverflowConditionOperations)
{
    RingBufferInfo ringBufferInfo;
    ringBufferInfo.overflow = false;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    EXPECT_EQ(ringBufferHelper.getOverflowIndication(), false);

    ringBufferHelper.setOverflowIndication();

    EXPECT_EQ(ringBufferHelper.getOverflowIndication(), true);
    EXPECT_EQ(ringBufferInfo.overflow, true);
}

/// @page RingBufferHelperUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the Initialize operations on the RingBufferInfo structure**
///
/// +----------+-------------------------------------------------------------+-----------------------------------+
/// |Test Step |        Description                                          |    Expected Result                |
/// +==========+=============================================================+===================================+
/// |  1       | Create an object of the RingBufferInfo structure            |                                   |
/// |          | with dummy values of its variables                          |                                   |
/// |          |                                                             |                                   |
/// +----------+-------------------------------------------------------------+-----------------------------------+
/// |  2       | Create an object of RingBufferHelper class by passing       |                                   |
/// |          | the reference of RingBufferInfo object                      |                                   |
/// |          |                                                             |                                   |
/// |          |                                                             |                                   |
/// +----------+-------------------------------------------------------------+-----------------------------------+
/// |  3       | Verify if the values of the RingBufferInfo variables        | | getOverflowIndication() = false |
/// |          | are reset when initialise() is invoked                      | | overflow =  false               |
/// |          |                                                             | | getWriteIndex() = 0U            |
/// |          |                                                             | | writeIndex =  0U                |
/// |          |                                                             | | size = 0U                       |
/// +----------+-------------------------------------------------------------+-----------------------------------+
///
/// @endverbatim
/// @}
TEST_F(RingBufferHelper_UT, VerifyInitialize)
{
    RingBufferInfo ringBufferInfo;
    ringBufferInfo.overflow = true;
    ringBufferInfo.size = 100U;
    ringBufferInfo.writeIndex = 99U;

    RingBufferHelper ringBufferHelper(ringBufferInfo);

    ringBufferHelper.initialize();

    EXPECT_EQ(ringBufferHelper.getOverflowIndication(), false);
    EXPECT_EQ(ringBufferInfo.overflow, false);
    EXPECT_EQ(ringBufferHelper.getWriteIndex(), 0U);
    EXPECT_EQ(ringBufferInfo.writeIndex, 0U);
    EXPECT_EQ(ringBufferInfo.size, 0U);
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
